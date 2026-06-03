#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QMouseEvent>
#include <QWheelEvent>
#include <memory>
#include "mesh.h"
#include "camera.h"

class GLViewport : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
    Q_OBJECT

public:
    explicit GLViewport(QWidget* parent = nullptr);
    ~GLViewport();

    void loadMesh(std::shared_ptr<Mesh> mesh);
    void clearMesh();
    void setDarkMode(bool isDark);

    // View controls
    void fitToView();
    void setFrontView();
    void setBackView();
    void setLeftView();
    void setRightView();
    void setTopView();
    void setBottomView();

    // Toggles
    void setWireframe(bool enabled);
    void setGridVisible(bool visible);
    bool isWireframe() const { return m_wireframe; }
    bool isGridVisible() const { return m_gridVisible; }

signals:
    void meshLoaded();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    void createShaders();
    void createGridBuffers();
    void drawGrid();
    void drawMesh();
    void drawBackground();

    Camera m_camera;
    std::shared_ptr<Mesh> m_mesh;

    // Shaders
    QOpenGLShaderProgram* m_meshShader = nullptr;
    QOpenGLShaderProgram* m_gridShader = nullptr;
    QOpenGLShaderProgram* m_bgShader = nullptr;

    // Grid
    GLuint m_gridVAO = 0;
    GLuint m_gridVBO = 0;
    int m_gridVertexCount = 0;

    // Background quad
    GLuint m_bgVAO = 0;
    GLuint m_bgVBO = 0;

    // State
    bool m_wireframe = false;
    bool m_gridVisible = true;
    bool m_isDark = true;
    QPoint m_lastMousePos;
    Qt::MouseButtons m_mouseButtons;
    bool m_initialized = false;
};
