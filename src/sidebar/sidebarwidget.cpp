#include "sidebarwidget.h"
#include "filetreemodel.h"
#include "../ui/confirmdialog.h"
#include "../ui/inputdialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QLineEdit>
#include <QTreeView>

SidebarWidget::SidebarWidget(QWidget* parent)
    : QWidget(parent)
{
    setFixedWidth(260);
    setObjectName("sidebarWidget");

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Search input
    auto* searchContainer = new QWidget(this);
    searchContainer->setObjectName("sidebarSearchContainer");
    auto* searchLayout = new QVBoxLayout(searchContainer);
    searchLayout->setContentsMargins(12, 12, 12, 12);

    m_searchInput = new QLineEdit(searchContainer);
    m_searchInput->setPlaceholderText("🔍 Search...");
    m_searchInput->setObjectName("sidebarSearch");
    searchLayout->addWidget(m_searchInput);
    layout->addWidget(searchContainer);

    // Separator
    auto* sep = new QWidget(this);
    sep->setFixedHeight(1);
    sep->setObjectName("sidebarSeparator");
    layout->addWidget(sep);

    // Tree view
    m_model = new FileTreeModel(this);
    m_treeView = new QTreeView(this);
    m_treeView->setModel(m_model);
    m_treeView->setHeaderHidden(true);
    m_treeView->setAnimated(true);
    m_treeView->setIndentation(20);
    m_treeView->setRootIsDecorated(true);
    m_treeView->setExpandsOnDoubleClick(true);
    m_treeView->setObjectName("sidebarTree");
    layout->addWidget(m_treeView, 1);

    // Connect
    connect(m_treeView, &QTreeView::clicked, this, &SidebarWidget::onItemClicked);
    connect(m_treeView, &QTreeView::doubleClicked, this, &SidebarWidget::onItemClicked);

    // Style this widget
    setDarkMode(true);
}

void SidebarWidget::setDarkMode(bool isDark) {
    const QString bg = isDark ? "#0f172a" : "#ffffff";
    const QString panelBg = isDark ? "#1e293b" : "#ffffff";
    const QString inputBg = isDark ? "#0f172a" : "#f8fafc";
    const QString border = isDark ? "#334155" : "#dbe3ee";
    const QString text = isDark ? "#f1f5f9" : "#111827";
    const QString muted = isDark ? "#cbd5e1" : "#334155";
    const QString selected = isDark ? "#1e3a6d" : "#e9eff6";

    setStyleSheet(QString(R"(
        #sidebarWidget {
            background: %1;
            border-right: 1px solid %2;
        }
        #sidebarSearchContainer {
            background: %3;
        }
        #sidebarSeparator {
            background: %2;
        }
    )").arg(panelBg, border, bg));

    m_searchInput->setStyleSheet(QString(R"(
        QLineEdit {
            background: %1;
            border: 1px solid %2;
            border-radius: 8px;
            padding: 8px 12px;
            color: %3;
            font-size: 13px;
        }
        QLineEdit:focus {
            border-color: #3b82f6;
        }
    )").arg(inputBg, border, text));

    m_treeView->setStyleSheet(QString(R"(
        QTreeView {
            background: %1;
            border: none;
            color: %2;
            font-size: 13px;
            outline: none;
        }
        QTreeView::item {
            min-height: 26px;
            padding: 3px 6px;
        }
        QTreeView::item:hover {
            background: rgba(59, 130, 246, 0.10);
        }
        QTreeView::item:selected {
            background: %3;
            color: %4;
            border-left: 3px solid #27304d;
        }
        QTreeView::branch {
            background: %1;
        }
    )").arg(bg, muted, selected, text));
}

void SidebarWidget::setLibrary(const QVector<std::shared_ptr<LibraryItem>>& items) {
    m_model->setLibrary(items);
    m_treeView->expandAll();
}

void SidebarWidget::setActiveFile(const QString& id) {
    m_activeFileId = id;
    QModelIndex idx = m_model->indexForId(id);
    if (idx.isValid()) {
        m_treeView->setCurrentIndex(idx);
        m_treeView->scrollTo(idx);
    }
}

void SidebarWidget::onItemClicked(const QModelIndex& index) {
    if (!index.isValid()) return;

    LibraryItem* item = m_model->itemFromIndex(index);
    if (!item) return;

    if (item->isFile()) {
        m_activeFileId = item->id;
        emit fileSelected(item->id, item->path);
    }
}
