#include "viewerwidget.h"
#include "glviewport.h"
#include "toolbar.h"
#include "../models/stlloader.h"
#include "../models/3dmloader.h"
#include <QVBoxLayout>
#include <QFileInfo>
#include <QDebug>

ViewerWidget::ViewerWidget(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    m_toolbar = new ViewerToolbar(this);
    layout->addWidget(m_toolbar);

    m_viewport = new GLViewport(this);
    layout->addWidget(m_viewport, 1);

    // Connect toolbar to viewport
    connect(m_toolbar, &ViewerToolbar::fitToView, m_viewport, &GLViewport::fitToView);
    connect(m_toolbar, &ViewerToolbar::frontView, m_viewport, &GLViewport::setFrontView);
    connect(m_toolbar, &ViewerToolbar::backView, m_viewport, &GLViewport::setBackView);
    connect(m_toolbar, &ViewerToolbar::leftView, m_viewport, &GLViewport::setLeftView);
    connect(m_toolbar, &ViewerToolbar::rightView, m_viewport, &GLViewport::setRightView);
    connect(m_toolbar, &ViewerToolbar::topView, m_viewport, &GLViewport::setTopView);
    connect(m_toolbar, &ViewerToolbar::bottomView, m_viewport, &GLViewport::setBottomView);
    connect(m_toolbar, &ViewerToolbar::wireframeToggled, m_viewport, &GLViewport::setWireframe);
    connect(m_toolbar, &ViewerToolbar::gridToggled, m_viewport, &GLViewport::setGridVisible);
}

void ViewerWidget::setDarkMode(bool isDark) {
    m_toolbar->setDarkMode(isDark);
    m_viewport->setDarkMode(isDark);
}

void ViewerWidget::loadFile(const QString& path) {
    QFileInfo fi(path);
    QString ext = fi.suffix().toLower();
    m_currentFileName = fi.fileName();

    std::shared_ptr<Mesh> mesh;

    if (ext == "stl") {
        StlLoader loader;
        mesh = loader.load(path);
    } else if (ext == "3dm") {
        Rhino3dmLoader loader;
        mesh = loader.load(path);
    }

    if (mesh) {
        m_viewport->loadMesh(mesh);
        emit fileLoaded(m_currentFileName);
        qDebug() << "Loaded:" << m_currentFileName
                 << "- Vertices:" << mesh->vertexCount()
                 << "- Triangles:" << mesh->triangleCount();
    } else {
        qWarning() << "Failed to load file:" << path;
    }
}

void ViewerWidget::clearView() {
    m_viewport->clearMesh();
    m_currentFileName.clear();
}
