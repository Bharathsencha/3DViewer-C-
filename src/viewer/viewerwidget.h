#pragma once
#include <QWidget>
#include <QString>
#include <memory>

class GLViewport;
class ViewerToolbar;
class Mesh;

class ViewerWidget : public QWidget {
    Q_OBJECT

public:
    explicit ViewerWidget(QWidget* parent = nullptr);

    void loadFile(const QString& path);
    void clearView();
    void setDarkMode(bool isDark);
    QString currentFileName() const { return m_currentFileName; }

    GLViewport* viewport() const { return m_viewport; }

signals:
    void fileLoaded(const QString& fileName);

private:
    GLViewport* m_viewport;
    ViewerToolbar* m_toolbar;
    QString m_currentFileName;
};
