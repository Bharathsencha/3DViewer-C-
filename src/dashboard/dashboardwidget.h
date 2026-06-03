#pragma once
#include <QWidget>
#include <QScrollArea>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QSet>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include "../library/librarymanager.h"
#include "../ui/breadcrumb.h"

class DashboardWidget : public QWidget {
    Q_OBJECT

public:
    explicit DashboardWidget(LibraryManager* libraryMgr, QWidget* parent = nullptr);
    void setDarkMode(bool isDark);

signals:
    void fileOpened(const QString& id, const QString& path);
    void themeToggled();

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void onLibraryChanged();
    void onNavigate(const QString& folderId);
    void onAddFiles();
    void onNewFolder();
    void onDeleteSelected();
    void onSortChanged(const QString& sortKey);

private:
    LibraryManager* m_libraryMgr;
    QString m_currentFolderId;

    QScrollArea* m_scrollArea;
    QWidget* m_contentWidget;
    QVBoxLayout* m_mainLayout;
    QLineEdit* m_searchInput;
    Breadcrumb* m_breadcrumb;
    QWidget* m_selectionBar;
    QLabel* m_selectionLabel;
    QWidget* m_foldersSection;
    QGridLayout* m_foldersGrid;
    QWidget* m_filesSection;
    QGridLayout* m_filesGrid;
    QWidget* m_emptyState;
    QPushButton* m_sortButton;
    bool m_isDark = true;

    QSet<QString> m_selectedIds;
    QString m_lastClickedId;
    int m_lastClickedIndex = -1;
    QString m_searchQuery;
    QString m_sortKey = "newest";

    void buildUI();
    void refreshView();
    void updateBreadcrumb();
    void updateSelectionBar();

    QVector<std::shared_ptr<LibraryItem>> getCurrentItems();
    QVector<QPair<QString, QString>> buildPath();

    QWidget* createFolderCard(std::shared_ptr<LibraryItem> folder, int index);
    QWidget* createFileCard(std::shared_ptr<LibraryItem> file, int index);
    void handleItemClick(QMouseEvent* event, const QString& id, int index, bool isFile);

    void clearGrid(QGridLayout* grid);
    void addCardsToGrid(QGridLayout* grid, const QVector<QWidget*>& cards);
    QString cardStyle(bool isSelected) const;
    QString separatorStyle() const;
    QString primaryTextStyle(int fontSize = 14) const;
    QVector<std::shared_ptr<LibraryItem>> sortItems(QVector<std::shared_ptr<LibraryItem>> items);
    QString getFileIconColor(const QString& filename);
    QString getFileIconText(const QString& filename);
};
