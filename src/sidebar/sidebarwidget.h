#pragma once
#include <QWidget>
#include <QTreeView>
#include <QLineEdit>
#include "../library/libraryitem.h"

class FileTreeModel;

class SidebarWidget : public QWidget {
    Q_OBJECT

public:
    explicit SidebarWidget(QWidget* parent = nullptr);

    void setLibrary(const QVector<std::shared_ptr<LibraryItem>>& items);
    void setActiveFile(const QString& id);
    void setDarkMode(bool isDark);

signals:
    void fileSelected(const QString& id, const QString& path);

private:
    QTreeView* m_treeView;
    QLineEdit* m_searchInput;
    FileTreeModel* m_model;
    QString m_activeFileId;

    void onItemClicked(const QModelIndex& index);
};
