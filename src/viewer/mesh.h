#pragma once

#include <QVector>
#include <QVector3D>
#include <QString>
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLFunctions_3_3_Core>

class Mesh {
public:
    Mesh();
    ~Mesh();

    // Geometry data
    QVector<float> vertices;   // x,y,z interleaved
    QVector<float> normals;    // nx,ny,nz interleaved
    QVector<unsigned int> indices;

    QString displayName;

    // Bounding box
    QVector3D bbMin;
    QVector3D bbMax;

    void computeBoundingBox();
    void computeFaceNormals();
    QVector3D center() const;
    QVector3D size() const;
    float diagonal() const;

    int vertexCount() const { return vertices.size() / 3; }
    int triangleCount() const { return indices.isEmpty() ? vertexCount() / 3 : indices.size() / 3; }

    // GPU upload
    void uploadToGPU(QOpenGLFunctions_3_3_Core* gl);
    void releaseGPU();
    bool isUploaded() const { return m_uploaded; }

    GLuint vao() const { return m_vao; }
    int drawCount() const { return indices.isEmpty() ? vertexCount() : indices.size(); }
    bool hasIndices() const { return !indices.isEmpty(); }

private:
    GLuint m_vao = 0;
    GLuint m_vboVertices = 0;
    GLuint m_vboNormals = 0;
    GLuint m_ebo = 0;
    bool m_uploaded = false;
};
