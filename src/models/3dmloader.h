#pragma once
#include "modelloader.h"

class Rhino3dmLoader : public ModelLoader {
public:
    Rhino3dmLoader() = default;
    ~Rhino3dmLoader() override = default;

    std::shared_ptr<Mesh> load(const QString& filePath) override;
    QStringList supportedExtensions() const override { return {"3dm"}; }
};
