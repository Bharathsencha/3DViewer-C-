#include "stlloader.h"
#include <QFile>
#include <QTextStream>
#include <QDataStream>
#include <QFileInfo>
#include <QDebug>
#include <cstring>

bool StlLoader::isBinaryStl(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return false;

    // Binary STL: 80-byte header + 4-byte triangle count + triangles
    if (file.size() < 84) return false;

    // Read first few bytes and check if it starts with "solid"
    QByteArray header = file.read(80);
    file.seek(80);

    // Read triangle count
    quint32 triCount = 0;
    file.read(reinterpret_cast<char*>(&triCount), 4);

    // Expected binary size: 80 + 4 + triCount * 50
    qint64 expectedSize = 84 + static_cast<qint64>(triCount) * 50;

    // If file size matches binary format, it's binary
    // Allow some tolerance for extra data
    if (file.size() >= expectedSize && file.size() <= expectedSize + 100) {
        return true;
    }

    // If starts with "solid" and size doesn't match binary, it's ASCII
    if (header.trimmed().startsWith("solid")) {
        // But some binary files also start with "solid"
        // Check if the expected binary size matches
        if (file.size() == expectedSize) return true;
        return false;
    }

    return true; // Default to binary if not clearly ASCII
}

std::shared_ptr<Mesh> StlLoader::load(const QString& filePath) {
    if (!QFileInfo::exists(filePath)) {
        qWarning() << "STL file not found:" << filePath;
        return nullptr;
    }

    if (isBinaryStl(filePath)) {
        return loadBinary(filePath);
    } else {
        return loadAscii(filePath);
    }
}

std::shared_ptr<Mesh> StlLoader::loadBinary(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open STL file:" << filePath;
        return nullptr;
    }

    auto mesh = std::make_shared<Mesh>();
    mesh->displayName = QFileInfo(filePath).fileName();

    // Skip 80-byte header
    file.seek(80);

    // Read triangle count
    quint32 triCount = 0;
    file.read(reinterpret_cast<char*>(&triCount), 4);

    if (triCount == 0) {
        qWarning() << "STL file has 0 triangles:" << filePath;
        return nullptr;
    }

    // Reserve space
    mesh->vertices.reserve(triCount * 9);
    mesh->normals.reserve(triCount * 9);

    // Each triangle: 12 bytes normal + 3 * 12 bytes vertices + 2 bytes attribute
    for (quint32 i = 0; i < triCount; i++) {
        float normal[3], v1[3], v2[3], v3[3];
        quint16 attrByteCount;

        if (file.read(reinterpret_cast<char*>(normal), 12) != 12) break;
        if (file.read(reinterpret_cast<char*>(v1), 12) != 12) break;
        if (file.read(reinterpret_cast<char*>(v2), 12) != 12) break;
        if (file.read(reinterpret_cast<char*>(v3), 12) != 12) break;
        if (file.read(reinterpret_cast<char*>(&attrByteCount), 2) != 2) break;

        // Add vertices
        mesh->vertices.append(v1[0]); mesh->vertices.append(v1[1]); mesh->vertices.append(v1[2]);
        mesh->vertices.append(v2[0]); mesh->vertices.append(v2[1]); mesh->vertices.append(v2[2]);
        mesh->vertices.append(v3[0]); mesh->vertices.append(v3[1]); mesh->vertices.append(v3[2]);

        // Add normals (same normal for all 3 vertices of the face)
        for (int j = 0; j < 3; j++) {
            mesh->normals.append(normal[0]);
            mesh->normals.append(normal[1]);
            mesh->normals.append(normal[2]);
        }
    }

    // Check if normals are zero and recompute if needed
    bool hasValidNormals = false;
    for (int i = 0; i < mesh->normals.size(); i++) {
        if (mesh->normals[i] != 0.0f) {
            hasValidNormals = true;
            break;
        }
    }
    if (!hasValidNormals) {
        mesh->computeFaceNormals();
    }

    mesh->computeBoundingBox();
    return mesh;
}

std::shared_ptr<Mesh> StlLoader::loadAscii(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open STL file:" << filePath;
        return nullptr;
    }

    auto mesh = std::make_shared<Mesh>();
    mesh->displayName = QFileInfo(filePath).fileName();

    QTextStream stream(&file);
    float nx = 0, ny = 0, nz = 0;

    while (!stream.atEnd()) {
        QString line = stream.readLine().trimmed();

        if (line.startsWith("facet normal")) {
            QStringList parts = line.simplified().split(' ');
            if (parts.size() >= 5) {
                nx = parts[2].toFloat();
                ny = parts[3].toFloat();
                nz = parts[4].toFloat();
            }
        } else if (line.startsWith("vertex")) {
            QStringList parts = line.simplified().split(' ');
            if (parts.size() >= 4) {
                mesh->vertices.append(parts[1].toFloat());
                mesh->vertices.append(parts[2].toFloat());
                mesh->vertices.append(parts[3].toFloat());
                mesh->normals.append(nx);
                mesh->normals.append(ny);
                mesh->normals.append(nz);
            }
        }
    }

    if (mesh->vertices.isEmpty()) {
        qWarning() << "No vertices found in ASCII STL:" << filePath;
        return nullptr;
    }

    mesh->computeBoundingBox();
    return mesh;
}
