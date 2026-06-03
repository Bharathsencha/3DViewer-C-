#pragma once
#include <QWidget>
#include <QToolButton>
#include <QHBoxLayout>

class GLViewport;

class ViewerToolbar : public QWidget {
    Q_OBJECT

public:
    explicit ViewerToolbar(QWidget* parent = nullptr);
    void setDarkMode(bool isDark);

signals:
    void fitToView();
    void frontView();
    void backView();
    void leftView();
    void rightView();
    void topView();
    void bottomView();
    void wireframeToggled(bool enabled);
    void gridToggled(bool visible);

private:
    QToolButton* createButton(const QString& text, const QString& tooltip);
    QToolButton* createToggleButton(const QString& text, const QString& tooltip);
    QWidget* createSeparator();
};
