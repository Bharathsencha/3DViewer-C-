#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVector>
#include <QPair>

class Breadcrumb : public QWidget {
    Q_OBJECT

public:
    explicit Breadcrumb(QWidget* parent = nullptr);

    // Set path as list of (id, name) pairs. Empty id = root
    void setPath(const QVector<QPair<QString, QString>>& path);

signals:
    void navigated(const QString& folderId);

private:
    QHBoxLayout* m_layout;
    void clear();
};
