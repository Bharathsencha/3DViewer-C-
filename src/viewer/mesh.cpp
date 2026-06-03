#include "mesh.h"
#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>
#include <cmath>
#include <limits>

Mesh::Mesh() {
    bbMin = QVector3D(std::numeric_limits<float>::max(),
                      std::numeric_limits<float>::max(),
                      std::numeric_limits<float>::max());
    bbMax = QVector3D(-std::numeric_limits<float>::max(),
                      -std::numeric_limits<float>::max(),
                      -std::numeric_limits<float>::max());
}

Mesh::~Mesh() {
    // GPU resources should be released before destruction via releaseGPU()
}

void Mesh::computeBoundingBox() {
    bbMin = QVector3D(std::numeric_limits<float>::max(),
                      std::numeric_limits<float>::max(),
                      std::numeric_limits<float>::max());
    bbMax = QVector3D(-std::numeric_limits<float>::max(),
                      -std::numeric_limits<float>::max(),
                      -std::numeric_limits<float>::max());

    for (int i = 0; i < vertices.size(); i += 3) {
        float x = vertices[i];
        float y = vertices[i + 1];
        float z = vertices[i + 2];

        if (x < bbMin.x()) bbMin.setX(x);
        if (y < bbMin.y()) bbMin.setY(y);
        if (z < bbMin.z()) bbMin.setZ(z);
        if (x > bbMax.x()) bbMax.setX(x);
        if (y > bbMax.y()) bbMax.setY(y);
        if (z > bbMax.z()) bbMax.setZ(z);
    }
}

void Mesh::computeFaceNormals() {
    normals.clear();
    normals.resize(vertices.size(), 0.0f);

    if (!indices.isEmpty()) {
        // Indexed mesh
        for (int i = 0; i < indices.size(); i += 3) {
            unsigned int i0 = indices[i];
            unsigned int i1 = indices[i + 1];
            unsigned int i2 = indices[i + 2];

            QVector3D v0(vertices[i0 * 3], vertices[i0 * 3 + 1], vertices[i0 * 3 + 2]);
            QVector3D v1(vertices[i1 * 3], vertices[i1 * 3 + 1], vertices[i1 * 3 + 2]);
            QVector3D v2(vertices[i2 * 3], vertices[i2 * 3 + 1], vertices[i2 * 3 + 2]);

            QVector3D edge1 = v1 - v0;
            QVector3D edge2 = v2 - v0;
            QVector3D normal = QVector3D::crossProduct(edge1, edge2).normalized();

            // Accumulate normals for smooth shading
            for (unsigned int idx : {i0, i1, i2}) {
                normals[idx * 3] += normal.x();
                normals[idx * 3 + 1] += normal.y();
                normals[idx * 3 + 2] += normal.z();
            }
        }
    } else {
        // Non-indexed mesh (every 3 vertices form a triangle)
        for (int i = 0; i < vertices.size(); i += 9) {
            QVector3D v0(vertices[i], vertices[i + 1], vertices[i + 2]);
            QVector3D v1(vertices[i + 3], vertices[i + 4], vertices[i + 5]);
            QVector3D v2(vertices[i + 6], vertices[i + 7], vertices[i + 8]);

            QVector3D edge1 = v1 - v0;
            QVector3D edge2 = v2 - v0;
            QVector3D normal = QVector3D::crossProduct(edge1, edge2).normalized();

            // Apply same normal to all 3 vertices of the face
            for (int j = 0; j < 3; j++) {
                normals[i + j * 3] = normal.x();
                normals[i + j * 3 + 1] = normal.y();
                normals[i + j * 3 + 2] = normal.z();
            }
        }
    }

    // Normalize accumulated normals (for indexed mesh with smooth shading)
    if (!indices.isEmpty()) {
        for (int i = 0; i < normals.size(); i += 3) {
            QVector3D n(normals[i], normals[i + 1], normals[i + 2]);
            n.normalize();
            normals[i] = n.x();
            normals[i + 1] = n.y();
            normals[i + 2] = n.z();
        }
    }
}

QVector3D Mesh::center() const {
    return (bbMin + bbMax) * 0.5f;
}

QVector3D Mesh::size() const {
    return bbMax - bbMin;
}

float Mesh::diagonal() const {
    return size().length();
}

void Mesh::uploadToGPU(QOpenGLFunctions_3_3_Core* gl) {
    if (m_uploaded) releaseGPU();

    gl->glGenVertexArrays(1, &m_vao);
    gl->glBindVertexArray(m_vao);

    // Vertex positions
    gl->glGenBuffers(1, &m_vboVertices);
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_vboVertices);
    gl->glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.constData(), GL_STATIC_DRAW);
    gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    gl->glEnableVertexAttribArray(0);

    // Normals
    if (!normals.isEmpty()) {
        gl->glGenBuffers(1, &m_vboNormals);
        gl->glBindBuffer(GL_ARRAY_BUFFER, m_vboNormals);
        gl->glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(float), normals.constData(), GL_STATIC_DRAW);
        gl->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
        gl->glEnableVertexAttribArray(1);
    }

    // Indices
    if (!indices.isEmpty()) {
        gl->glGenBuffers(1, &m_ebo);
        gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        gl->glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.constData(), GL_STATIC_DRAW);
    }

    gl->glBindVertexArray(0);
    m_uploaded = true;
}

void Mesh::releaseGPU() {
    auto* ctx = QOpenGLContext::currentContext();
    if (!ctx) return;
    auto* gl = ctx->extraFunctions();
    if (!gl) return;

    if (m_vao) { gl->glDeleteVertexArrays(1, &m_vao); m_vao = 0; }
    if (m_vboVertices) { gl->glDeleteBuffers(1, &m_vboVertices); m_vboVertices = 0; }
    if (m_vboNormals) { gl->glDeleteBuffers(1, &m_vboNormals); m_vboNormals = 0; }
    if (m_ebo) { gl->glDeleteBuffers(1, &m_ebo); m_ebo = 0; }
    m_uploaded = false;
}
