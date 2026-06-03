#pragma once
#include "modelloader.h"

class StlLoader : public ModelLoader {
public:
    std::shared_ptr<Mesh> load(const QString& filePath) override;
    QStringList supportedExtensions() const override { return {"stl"}; }

private:
    std::shared_ptr<Mesh> loadAscii(const QString& filePath);
    std::shared_ptr<Mesh> loadBinary(const QString& filePath);
    bool isBinaryStl(const QString& filePath);
};
