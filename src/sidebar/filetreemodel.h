#pragma once
#include "../library/libraryitem.h"
#include <QAbstractItemModel>
#include <QVector>
#include <memory>

class FileTreeModel : public QAbstractItemModel {
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TypeRole,
        PathRole,
        NameRole
    };

    explicit FileTreeModel(QObject* parent = nullptr);

    void setLibrary(const QVector<std::shared_ptr<LibraryItem>>& items);

    // QAbstractItemModel interface
    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    LibraryItem* itemFromIndex(const QModelIndex& index) const;
    QModelIndex indexForId(const QString& id, const QModelIndex& parent = QModelIndex()) const;

private:
    QVector<std::shared_ptr<LibraryItem>> m_rootItems;

    LibraryItem* getItem(const QModelIndex& index) const;
    QModelIndex findParentIndex(LibraryItem* child) const;
    int findRow(LibraryItem* item, const QVector<std::shared_ptr<LibraryItem>>& siblings) const;
};
