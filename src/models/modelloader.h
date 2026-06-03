#pragma once
#include "../viewer/mesh.h"
#include <memory>
#include <QString>
#include <QStringList>

class ModelLoader {
public:
    virtual ~ModelLoader() = default;
    virtual std::shared_ptr<Mesh> load(const QString& filePath) = 0;
    virtual QStringList supportedExtensions() const = 0;
};
