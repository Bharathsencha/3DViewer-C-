#pragma once
#include <QString>
#include <QVector>
#include <QJsonObject>
#include <QJsonArray>
#include <memory>

struct LibraryItem {
    QString id;
    QString name;
    QString type; // "folder" or "file"
    QString path; // file path on disk (for files only)
    qint64 size = 0;
    qint64 timestamp = 0;
    QVector<std::shared_ptr<LibraryItem>> children;

    QJsonObject toJson() const;
    static std::shared_ptr<LibraryItem> fromJson(const QJsonObject& obj);

    bool isFolder() const { return type == "folder"; }
    bool isFile() const { return type == "file"; }
    int childCount() const { return children.size(); }

    static QString generateId();
};
