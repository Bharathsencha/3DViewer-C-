#include "glviewport.h"
#include <QDebug>
#include <QtMath>
#include <QSurfaceFormat>

// Shader sources embedded as strings
static const char* meshVertexShader = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;

out vec3 vNormal;
out vec3 vFragPos;
out vec3 vViewPos;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vFragPos = worldPos.xyz;
    vNormal = normalize(uNormalMatrix * aNormal);
    vViewPos = (inverse(uView) * vec4(0,0,0,1)).xyz;
    gl_Position = uProjection * uView * worldPos;
}
)";

static const char* meshFragmentShader = R"(
#version 330 core
in vec3 vNormal;
in vec3 vFragPos;
in vec3 vViewPos;

uniform vec3 uObjectColor;
uniform vec3 uLightDir1;
uniform vec3 uLightDir2;
uniform vec3 uLightColor;
uniform float uAmbient;

out vec4 FragColor;

void main() {
    vec3 norm = normalize(vNormal);
    vec3 viewDir = normalize(vViewPos - vFragPos);

    // Flip normal if facing away from camera (two-sided lighting)
    if (dot(norm, viewDir) < 0.0)
        norm = -norm;

    // Key light (main directional)
    vec3 lightDir1 = normalize(uLightDir1);
    float diff1 = max(dot(norm, lightDir1), 0.0);
    vec3 reflect1 = reflect(-lightDir1, norm);
    float spec1 = pow(max(dot(viewDir, reflect1), 0.0), 32.0);

    // Fill light (softer, from opposite side)
    vec3 lightDir2 = normalize(uLightDir2);
    float diff2 = max(dot(norm, lightDir2), 0.0) * 0.4;

    // Rim light (from behind, for edge highlighting)
    float rim = 1.0 - max(dot(viewDir, norm), 0.0);
    rim = smoothstep(0.6, 1.0, rim) * 0.15;

    vec3 ambient = uAmbient * uObjectColor;
    vec3 diffuse = (diff1 + diff2) * uObjectColor * uLightColor;
    vec3 specular = spec1 * 0.3 * uLightColor;
    vec3 rimColor = rim * vec3(0.6, 0.7, 0.9);

    vec3 result = ambient + diffuse + specular + rimColor;
    // Tone mapping
    result = result / (result + vec3(1.0));
    // Gamma correction
    result = pow(result, vec3(1.0/2.2));

    FragColor = vec4(result, 1.0);
}
)";

static const char* gridVertexShader = R"(
#version 330 core
layout(location = 0) in vec3 aPos;

uniform mat4 uView;
uniform mat4 uProjection;

out float vDist;

void main() {
    gl_Position = uProjection * uView * vec4(aPos, 1.0);
    vDist = length(aPos.xz);
}
)";

static const char* gridFragmentShader = R"(
#version 330 core
in float vDist;
out vec4 FragColor;

uniform float uMaxDist;

void main() {
    float alpha = 1.0 - smoothstep(0.0, uMaxDist, vDist);
    FragColor = vec4(0.4, 0.4, 0.5, alpha * 0.25);
}
)";

static const char* bgVertexShader = R"(
#version 330 core
layout(location = 0) in vec2 aPos;
out vec2 vUV;
void main() {
    vUV = aPos * 0.5 + 0.5;
    gl_Position = vec4(aPos, 0.999, 1.0);
}
)";

static const char* bgFragmentShader = R"(
#version 330 core
in vec2 vUV;
out vec4 FragColor;
uniform vec3 uTopColor;
uniform vec3 uBottomColor;
void main() {
    vec3 color = mix(uBottomColor, uTopColor, vUV.y);
    FragColor = vec4(color, 1.0);
}
)";


GLViewport::GLViewport(QWidget* parent)
    : QOpenGLWidget(parent)
    , m_wireframe(false)
    , m_gridVisible(false)
{
    QSurfaceFormat fmt;
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setSamples(4);
    fmt.setDepthBufferSize(24);
    fmt.setStencilBufferSize(8);
    setFormat(fmt);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
}

GLViewport::~GLViewport() {
    makeCurrent();
    if (m_mesh && m_mesh->isUploaded()) {
        m_mesh->releaseGPU();
    }
    delete m_meshShader;
    delete m_gridShader;
    delete m_bgShader;
    if (m_gridVAO) glDeleteVertexArrays(1, &m_gridVAO);
    if (m_gridVBO) glDeleteBuffers(1, &m_gridVBO);
    if (m_bgVAO) glDeleteVertexArrays(1, &m_bgVAO);
    if (m_bgVBO) glDeleteBuffers(1, &m_bgVBO);
    doneCurrent();
}

void GLViewport::initializeGL() {
    if (!initializeOpenGLFunctions()) {
        qCritical() << "Failed to initialize OpenGL 3.3 Core functions";
        return;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    createShaders();
    createGridBuffers();

    // Create background quad
    float bgQuad[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
        -1.0f,  1.0f,
         1.0f,  1.0f,
    };
    glGenVertexArrays(1, &m_bgVAO);
    glGenBuffers(1, &m_bgVBO);
    glBindVertexArray(m_bgVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_bgVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bgQuad), bgQuad, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    m_initialized = true;
}

void GLViewport::createShaders() {
    // Mesh shader
    m_meshShader = new QOpenGLShaderProgram(this);
    m_meshShader->addShaderFromSourceCode(QOpenGLShader::Vertex, meshVertexShader);
    m_meshShader->addShaderFromSourceCode(QOpenGLShader::Fragment, meshFragmentShader);
    if (!m_meshShader->link()) {
        qCritical() << "Mesh shader link failed:" << m_meshShader->log();
    }

    // Grid shader
    m_gridShader = new QOpenGLShaderProgram(this);
    m_gridShader->addShaderFromSourceCode(QOpenGLShader::Vertex, gridVertexShader);
    m_gridShader->addShaderFromSourceCode(QOpenGLShader::Fragment, gridFragmentShader);
    if (!m_gridShader->link()) {
        qCritical() << "Grid shader link failed:" << m_gridShader->log();
    }

    // Background shader
    m_bgShader = new QOpenGLShaderProgram(this);
    m_bgShader->addShaderFromSourceCode(QOpenGLShader::Vertex, bgVertexShader);
    m_bgShader->addShaderFromSourceCode(QOpenGLShader::Fragment, bgFragmentShader);
    if (!m_bgShader->link()) {
        qCritical() << "Background shader link failed:" << m_bgShader->log();
    }
}

void GLViewport::createGridBuffers() {
    QVector<float> gridVerts;
    float gridSize = 20.0f;
    float step = 1.0f;

    for (float i = -gridSize; i <= gridSize; i += step) {
        // Lines along X
        gridVerts << i << 0.0f << -gridSize;
        gridVerts << i << 0.0f << gridSize;
        // Lines along Z
        gridVerts << -gridSize << 0.0f << i;
        gridVerts << gridSize << 0.0f << i;
    }

    m_gridVertexCount = gridVerts.size() / 3;

    glGenVertexArrays(1, &m_gridVAO);
    glGenBuffers(1, &m_gridVBO);
    glBindVertexArray(m_gridVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_gridVBO);
    glBufferData(GL_ARRAY_BUFFER, gridVerts.size() * sizeof(float), gridVerts.constData(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

void GLViewport::resizeGL(int w, int h) {
    glViewport(0, 0, w, h);
}

void GLViewport::paintGL() {
    // Draw gradient background (no depth test)
    drawBackground();

    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    float aspect = width() > 0 ? float(width()) / float(height()) : 1.0f;
    QMatrix4x4 view = m_camera.viewMatrix();
    QMatrix4x4 projection = m_camera.projectionMatrix(aspect);

    // Draw grid
    if (m_gridVisible) {
        drawGrid();
    }

    // Draw mesh
    if (m_mesh) {
        drawMesh();
    }
}

void GLViewport::drawBackground() {
    glDisable(GL_DEPTH_TEST);
    m_bgShader->bind();
    if (m_isDark) {
        m_bgShader->setUniformValue("uTopColor", QVector3D(0.18f, 0.18f, 0.27f));
        m_bgShader->setUniformValue("uBottomColor", QVector3D(0.10f, 0.10f, 0.18f));
    } else {
        m_bgShader->setUniformValue("uTopColor", QVector3D(1.0f, 1.0f, 1.0f));
        m_bgShader->setUniformValue("uBottomColor", QVector3D(0.96f, 0.97f, 0.98f));
    }
    glBindVertexArray(m_bgVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
    m_bgShader->release();
    glEnable(GL_DEPTH_TEST);
}

void GLViewport::setDarkMode(bool isDark) {
    m_isDark = isDark;
    update();
}

void GLViewport::drawGrid() {
    float aspect = width() > 0 ? float(width()) / float(height()) : 1.0f;
    QMatrix4x4 view = m_camera.viewMatrix();
    QMatrix4x4 projection = m_camera.projectionMatrix(aspect);

    m_gridShader->bind();
    m_gridShader->setUniformValue("uView", view);
    m_gridShader->setUniformValue("uProjection", projection);
    m_gridShader->setUniformValue("uMaxDist", 25.0f);

    glBindVertexArray(m_gridVAO);
    glDrawArrays(GL_LINES, 0, m_gridVertexCount);
    glBindVertexArray(0);
    m_gridShader->release();
}

void GLViewport::drawMesh() {
    if (!m_mesh || !m_mesh->isUploaded()) return;

    float aspect = width() > 0 ? float(width()) / float(height()) : 1.0f;
    QMatrix4x4 view = m_camera.viewMatrix();
    QMatrix4x4 projection = m_camera.projectionMatrix(aspect);
    QMatrix4x4 model;

    m_meshShader->bind();
    m_meshShader->setUniformValue("uModel", model);
    m_meshShader->setUniformValue("uView", view);
    m_meshShader->setUniformValue("uProjection", projection);
    m_meshShader->setUniformValue("uNormalMatrix", model.normalMatrix());

    // Object color - pleasant metallic gray-blue
    m_meshShader->setUniformValue("uObjectColor", QVector3D(0.72f, 0.72f, 0.78f));

    // Lighting
    QVector3D camPos = m_camera.position();
    QVector3D lightDir1 = (camPos - m_camera.target()).normalized();
    lightDir1 = QVector3D(lightDir1.x() + 0.3f, lightDir1.y() + 0.5f, lightDir1.z() + 0.2f).normalized();
    QVector3D lightDir2 = QVector3D(-lightDir1.x(), 0.3f, -lightDir1.z()).normalized();

    m_meshShader->setUniformValue("uLightDir1", lightDir1);
    m_meshShader->setUniformValue("uLightDir2", lightDir2);
    m_meshShader->setUniformValue("uLightColor", QVector3D(1.0f, 0.98f, 0.95f));
    m_meshShader->setUniformValue("uAmbient", 0.18f);

    glBindVertexArray(m_mesh->vao());

    if (m_wireframe) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }

    if (m_mesh->hasIndices()) {
        glDrawElements(GL_TRIANGLES, m_mesh->drawCount(), GL_UNSIGNED_INT, nullptr);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, m_mesh->drawCount());
    }

    if (m_wireframe) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    glBindVertexArray(0);
    m_meshShader->release();
}

void GLViewport::loadMesh(std::shared_ptr<Mesh> mesh) {
    makeCurrent();

    if (m_mesh && m_mesh->isUploaded()) {
        m_mesh->releaseGPU();
    }

    m_mesh = mesh;
    if (m_mesh) {
        if (m_mesh->normals.isEmpty() || m_mesh->normals.size() != m_mesh->vertices.size()) {
            m_mesh->computeFaceNormals();
        }
        m_mesh->computeBoundingBox();
        m_mesh->uploadToGPU(this);

        // Fit camera to model
        m_camera.fitToBox(m_mesh->bbMin, m_mesh->bbMax);

        // Scale grid to model
        float diag = m_mesh->diagonal();
        if (diag > 0) {
            // Recreate grid based on model size
            QVector<float> gridVerts;
            float gridSize = diag * 2.0f;
            float step = diag / 20.0f;
            if (step < 0.001f) step = 0.001f;

            int lineCount = 0;
            for (float i = -gridSize; i <= gridSize; i += step) {
                if (lineCount > 200) break; // Cap grid lines
                gridVerts << i << m_mesh->bbMin.y() << -gridSize;
                gridVerts << i << m_mesh->bbMin.y() << gridSize;
                gridVerts << -gridSize << m_mesh->bbMin.y() << i;
                gridVerts << gridSize << m_mesh->bbMin.y() << i;
                lineCount += 2;
            }

            m_gridVertexCount = gridVerts.size() / 3;
            glBindBuffer(GL_ARRAY_BUFFER, m_gridVBO);
            glBufferData(GL_ARRAY_BUFFER, gridVerts.size() * sizeof(float), gridVerts.constData(), GL_STATIC_DRAW);
        }

        emit meshLoaded();
    }

    doneCurrent();
    update();
}

void GLViewport::clearMesh() {
    makeCurrent();
    if (m_mesh && m_mesh->isUploaded()) {
        m_mesh->releaseGPU();
    }
    m_mesh = nullptr;
    doneCurrent();
    update();
}

void GLViewport::fitToView() {
    if (m_mesh) {
        m_camera.fitToBox(m_mesh->bbMin, m_mesh->bbMax);
        update();
    }
}

void GLViewport::setFrontView()  { m_camera.setFrontView();  update(); }
void GLViewport::setBackView()   { m_camera.setBackView();   update(); }
void GLViewport::setLeftView()   { m_camera.setLeftView();   update(); }
void GLViewport::setRightView()  { m_camera.setRightView();  update(); }
void GLViewport::setTopView()    { m_camera.setTopView();    update(); }
void GLViewport::setBottomView() { m_camera.setBottomView(); update(); }

void GLViewport::setWireframe(bool enabled) {
    m_wireframe = enabled;
    update();
}

void GLViewport::setGridVisible(bool visible) {
    m_gridVisible = visible;
    update();
}

void GLViewport::mousePressEvent(QMouseEvent* event) {
    m_lastMousePos = event->pos();
    m_mouseButtons = event->buttons();
}

void GLViewport::mouseMoveEvent(QMouseEvent* event) {
    if (m_mouseButtons == Qt::NoButton) return;

    int dx = event->pos().x() - m_lastMousePos.x();
    int dy = event->pos().y() - m_lastMousePos.y();

    if (m_mouseButtons & Qt::LeftButton) {
        if (event->modifiers() & Qt::ShiftModifier) {
            m_camera.pan(dx, dy);
        } else {
            m_camera.orbit(dx, dy);
        }
    } else if (m_mouseButtons & Qt::MiddleButton) {
        m_camera.pan(dx, dy);
    } else if (m_mouseButtons & Qt::RightButton) {
        m_camera.zoom(dy * 0.01f);
    }

    m_lastMousePos = event->pos();
    update();
}

void GLViewport::mouseReleaseEvent(QMouseEvent* event) {
    m_mouseButtons = event->buttons();
}

void GLViewport::wheelEvent(QWheelEvent* event) {
    float delta = event->angleDelta().y() / 120.0f;
    m_camera.zoom(delta);
    update();
}
