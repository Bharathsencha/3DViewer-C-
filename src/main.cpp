#include <QApplication>
#include <QSurfaceFormat>
#include "mainwindow.h"

int main(int argc, char* argv[]) {
    // Set OpenGL defaults before creating QApplication
    QSurfaceFormat fmt;
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setSamples(4);
    fmt.setDepthBufferSize(24);
    fmt.setStencilBufferSize(8);
    QSurfaceFormat::setDefaultFormat(fmt);

    QApplication app(argc, argv);
    app.setApplicationName("3DViewer");
    app.setOrganizationName("3DViewerCpp");
    app.setApplicationDisplayName("3D Viewer");

    // Set default font
    QFont font("Inter", 10);
    font.setStyleStrategy(QFont::PreferAntialias);
    app.setFont(font);

    MainWindow window;
    window.show();

    return app.exec();
}
