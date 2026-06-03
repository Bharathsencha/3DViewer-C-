#pragma once
#include "libraryitem.h"
#include <QObject>
#include <QVector>

class LibraryManager : public QObject {
    Q_OBJECT

public:
    explicit LibraryManager(QObject* parent = nullptr);

    void load();
    void save();

    const QVector<std::shared_ptr<LibraryItem>>& rootItems() const { return m_items; }

    void addFile(const QString& parentId, const QString& filePath);
    void addFolder(const QString& parentId, const QString& name);
    void removeItem(const QString& id);
    void removeItems(const QStringList& ids);
    void renameItem(const QString& id, const QString& newName);

    std::shared_ptr<LibraryItem> findItem(const QString& id) const;
    std::shared_ptr<LibraryItem> findParent(const QString& childId) const;

signals:
    void libraryChanged();

private:
    QVector<std::shared_ptr<LibraryItem>> m_items;
    QString m_savePath;

    std::shared_ptr<LibraryItem> findInList(const QString& id,
        const QVector<std::shared_ptr<LibraryItem>>& list) const;
    std::shared_ptr<LibraryItem> findParentInList(const QString& childId,
        const QVector<std::shared_ptr<LibraryItem>>& list) const;
    bool removeFromList(const QString& id,
        QVector<std::shared_ptr<LibraryItem>>& list);
    void addToParent(const QString& parentId,
        std::shared_ptr<LibraryItem> item,
        QVector<std::shared_ptr<LibraryItem>>& list);
};
