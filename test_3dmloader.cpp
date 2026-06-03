#include <iostream>
#include <QCoreApplication>
#include "models/3dmloader.h"

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    auto mesh = Rhino3dmLoader::load("/home/bharath/Downloads/1.3dm");
    if (mesh) {
        std::cout << "Mesh loaded: " << mesh->vertices.size() / 3 << " vertices\n";
    } else {
        std::cout << "Failed to load mesh\n";
    }
    return 0;
}
