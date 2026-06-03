#include "filetreemodel.h"
#include <QApplication>
#include <QStyle>

FileTreeModel::FileTreeModel(QObject* parent)
    : QAbstractItemModel(parent)
{
}

void FileTreeModel::setLibrary(const QVector<std::shared_ptr<LibraryItem>>& items) {
    beginResetModel();
    m_rootItems = items;
    endResetModel();
}

QModelIndex FileTreeModel::index(int row, int column, const QModelIndex& parent) const {
    if (!hasIndex(row, column, parent)) return QModelIndex();

    if (!parent.isValid()) {
        if (row < m_rootItems.size()) {
            return createIndex(row, column, m_rootItems[row].get());
        }
    } else {
        LibraryItem* parentItem = static_cast<LibraryItem*>(parent.internalPointer());
        if (parentItem && row < parentItem->children.size()) {
            return createIndex(row, column, parentItem->children[row].get());
        }
    }

    return QModelIndex();
}

QModelIndex FileTreeModel::parent(const QModelIndex& child) const {
    if (!child.isValid()) return QModelIndex();

    LibraryItem* childItem = static_cast<LibraryItem*>(child.internalPointer());
    if (!childItem) return QModelIndex();

    // Check if it's a root item
    for (int i = 0; i < m_rootItems.size(); i++) {
        if (m_rootItems[i].get() == childItem) {
            return QModelIndex();
        }
    }

    // Find parent by searching the tree
    return findParentIndex(childItem);
}

QModelIndex FileTreeModel::findParentIndex(LibraryItem* child) const {
    // Search recursively through the tree
    std::function<QModelIndex(const QVector<std::shared_ptr<LibraryItem>>&, LibraryItem*)> search;
    search = [&](const QVector<std::shared_ptr<LibraryItem>>& items, LibraryItem* target) -> QModelIndex {
        for (int i = 0; i < items.size(); i++) {
            auto& item = items[i];
            if (item->isFolder()) {
                for (int j = 0; j < item->children.size(); j++) {
                    if (item->children[j].get() == target) {
                        // Found parent - now need to find its row in its own parent
                        // Check if it's a root item
                        for (int k = 0; k < m_rootItems.size(); k++) {
                            if (m_rootItems[k].get() == item.get()) {
                                return createIndex(k, 0, item.get());
                            }
                        }
                        // Otherwise recurse up
                        return createIndex(i, 0, item.get());
                    }
                }
                QModelIndex result = search(item->children, target);
                if (result.isValid()) return result;
            }
        }
        return QModelIndex();
    };

    return search(m_rootItems, child);
}

int FileTreeModel::rowCount(const QModelIndex& parent) const {
    if (!parent.isValid()) return m_rootItems.size();

    LibraryItem* item = static_cast<LibraryItem*>(parent.internalPointer());
    if (item && item->isFolder()) return item->children.size();

    return 0;
}

int FileTreeModel::columnCount(const QModelIndex& /*parent*/) const {
    return 1;
}

QVariant FileTreeModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid()) return QVariant();

    LibraryItem* item = static_cast<LibraryItem*>(index.internalPointer());
    if (!item) return QVariant();

    switch (role) {
        case Qt::DisplayRole:
        case NameRole:
            return item->name;
        case IdRole:
            return item->id;
        case TypeRole:
            return item->type;
        case PathRole:
            return item->path;
        case Qt::DecorationRole:
            if (item->isFolder()) {
                return QApplication::style()->standardIcon(QStyle::SP_DirIcon);
            }
            return QApplication::style()->standardIcon(QStyle::SP_FileIcon);
        default:
            return QVariant();
    }
}

Qt::ItemFlags FileTreeModel::flags(const QModelIndex& index) const {
    if (!index.isValid()) return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

LibraryItem* FileTreeModel::itemFromIndex(const QModelIndex& index) const {
    if (!index.isValid()) return nullptr;
    return static_cast<LibraryItem*>(index.internalPointer());
}

QModelIndex FileTreeModel::indexForId(const QString& id, const QModelIndex& parent) const {
    int rows = rowCount(parent);
    for (int i = 0; i < rows; i++) {
        QModelIndex idx = index(i, 0, parent);
        LibraryItem* item = itemFromIndex(idx);
        if (item && item->id == id) return idx;
        if (item && item->isFolder()) {
            QModelIndex found = indexForId(id, idx);
            if (found.isValid()) return found;
        }
    }
    return QModelIndex();
}

int FileTreeModel::findRow(LibraryItem* item, const QVector<std::shared_ptr<LibraryItem>>& siblings) const {
    for (int i = 0; i < siblings.size(); i++) {
        if (siblings[i].get() == item) return i;
    }
    return -1;
}
