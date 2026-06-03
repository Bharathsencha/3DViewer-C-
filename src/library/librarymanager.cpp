#include "librarymanager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QFileInfo>
#include <QDateTime>
#include <QDebug>

LibraryManager::LibraryManager(QObject* parent)
    : QObject(parent)
{
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(configDir);
    m_savePath = configDir + "/library.json";
}

void LibraryManager::load() {
    m_items.clear();

    QFile file(m_savePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "No library file found, starting fresh";
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (!doc.isArray()) {
        qWarning() << "Invalid library format";
        return;
    }

    QJsonArray arr = doc.array();
    for (const auto& val : arr) {
        auto item = LibraryItem::fromJson(val.toObject());
        if (item) {
            m_items.append(item);
        }
    }

    qDebug() << "Library loaded:" << m_items.size() << "root items from" << m_savePath;
}

void LibraryManager::save() {
    QJsonArray arr;
    for (const auto& item : m_items) {
        arr.append(item->toJson());
    }

    QJsonDocument doc(arr);
    QFile file(m_savePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    } else {
        qWarning() << "Failed to save library to" << m_savePath;
    }
}

void LibraryManager::addFile(const QString& parentId, const QString& filePath) {
    auto item = std::make_shared<LibraryItem>();
    item->id = LibraryItem::generateId();
    item->name = QFileInfo(filePath).fileName();
    item->type = "file";
    item->path = filePath;
    item->timestamp = QDateTime::currentMSecsSinceEpoch();

    QFileInfo fi(filePath);
    item->size = fi.size();

    if (parentId.isEmpty()) {
        m_items.append(item);
    } else {
        addToParent(parentId, item, m_items);
    }

    save();
    emit libraryChanged();
}

void LibraryManager::addFolder(const QString& parentId, const QString& name) {
    auto item = std::make_shared<LibraryItem>();
    item->id = LibraryItem::generateId();
    item->name = name;
    item->type = "folder";
    item->timestamp = QDateTime::currentMSecsSinceEpoch();

    if (parentId.isEmpty()) {
        m_items.append(item);
    } else {
        addToParent(parentId, item, m_items);
    }

    save();
    emit libraryChanged();
}

void LibraryManager::removeItem(const QString& id) {
    removeFromList(id, m_items);
    save();
    emit libraryChanged();
}

void LibraryManager::removeItems(const QStringList& ids) {
    for (const auto& id : ids) {
        removeFromList(id, m_items);
    }
    save();
    emit libraryChanged();
}

void LibraryManager::renameItem(const QString& id, const QString& newName) {
    auto item = findItem(id);
    if (item) {
        item->name = newName;
        save();
        emit libraryChanged();
    }
}

std::shared_ptr<LibraryItem> LibraryManager::findItem(const QString& id) const {
    return findInList(id, m_items);
}

std::shared_ptr<LibraryItem> LibraryManager::findParent(const QString& childId) const {
    return findParentInList(childId, m_items);
}

std::shared_ptr<LibraryItem> LibraryManager::findInList(const QString& id,
    const QVector<std::shared_ptr<LibraryItem>>& list) const
{
    for (const auto& item : list) {
        if (item->id == id) return item;
        if (item->isFolder()) {
            auto found = findInList(id, item->children);
            if (found) return found;
        }
    }
    return nullptr;
}

std::shared_ptr<LibraryItem> LibraryManager::findParentInList(const QString& childId,
    const QVector<std::shared_ptr<LibraryItem>>& list) const
{
    for (const auto& item : list) {
        if (item->isFolder()) {
            for (const auto& child : item->children) {
                if (child->id == childId) return item;
            }
            auto found = findParentInList(childId, item->children);
            if (found) return found;
        }
    }
    return nullptr;
}

bool LibraryManager::removeFromList(const QString& id,
    QVector<std::shared_ptr<LibraryItem>>& list)
{
    for (int i = 0; i < list.size(); i++) {
        if (list[i]->id == id) {
            list.removeAt(i);
            return true;
        }
        if (list[i]->isFolder()) {
            if (removeFromList(id, list[i]->children)) return true;
        }
    }
    return false;
}

void LibraryManager::addToParent(const QString& parentId,
    std::shared_ptr<LibraryItem> item,
    QVector<std::shared_ptr<LibraryItem>>& list)
{
    for (auto& existing : list) {
        if (existing->id == parentId) {
            existing->children.append(item);
            return;
        }
        if (existing->isFolder()) {
            addToParent(parentId, item, existing->children);
        }
    }
}
