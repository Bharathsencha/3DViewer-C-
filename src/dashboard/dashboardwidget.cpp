#include "dashboardwidget.h"
#include "../ui/confirmdialog.h"
#include <QFileDialog>
#include "../ui/inputdialog.h"
#include "flowlayout.h"
#include <QMouseEvent>
#include <QMenu>
#include <QApplication>
#include <QGraphicsDropShadowEffect>
#include <QResizeEvent>
#include <algorithm>

DashboardWidget::DashboardWidget(LibraryManager* libraryMgr, QWidget* parent)
    : QWidget(parent)
    , m_libraryMgr(libraryMgr)
{
    setAcceptDrops(true);
    buildUI();

    connect(m_libraryMgr, &LibraryManager::libraryChanged, this, &DashboardWidget::onLibraryChanged);
    refreshView();
}

void DashboardWidget::buildUI() {
    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setObjectName("dashboardScroll");
    m_scrollArea->setStyleSheet(R"(
        #dashboardScroll {
            background: #0f172a;
            border: none;
        }
        QScrollBar:vertical {
            background: #0f172a;
            width: 8px;
            margin: 0;
        }
        QScrollBar::handle:vertical {
            background: #334155;
            border-radius: 4px;
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background: #475569;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0;
        }
    )");

    m_contentWidget = new QWidget();
    m_contentWidget->setStyleSheet("background: #0f172a;");
    m_mainLayout = new QVBoxLayout(m_contentWidget);
    m_mainLayout->setContentsMargins(48, 32, 48, 32);
    m_mainLayout->setSpacing(24);

    // === HEADER ROW ===
    auto* headerRow = new QHBoxLayout();
    headerRow->setSpacing(16);

    auto* titleLabel = new QLabel("3D Viewer", this);
    titleLabel->setObjectName("dashboardTitle");
    titleLabel->setStyleSheet("color: #3b82f6; font-size: 32px; font-weight: 800;");
    headerRow->addWidget(titleLabel);
    headerRow->addStretch();

    // Search
    m_searchInput = new QLineEdit(this);
    m_searchInput->setPlaceholderText("🔍 Search...");
    m_searchInput->setFixedWidth(180);
    m_searchInput->setStyleSheet(R"(
        QLineEdit {
            background: #1e293b;
            border: 1px solid #334155;
            border-radius: 20px;
            padding: 8px 16px;
            color: #f1f5f9;
            font-size: 14px;
        }
        QLineEdit:focus {
            border-color: #3b82f6;
        }
    )");
    connect(m_searchInput, &QLineEdit::textChanged, this, [this](const QString& text) {
        m_searchQuery = text;
        refreshView();
    });
    headerRow->addWidget(m_searchInput);

    // Theme Toggle Button
    auto* themeToggleBtn = new QPushButton("☀️ Theme", this);
    themeToggleBtn->setObjectName("dashboardPillButton");
    themeToggleBtn->setCursor(Qt::PointingHandCursor);
    themeToggleBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b;
            color: #f1f5f9;
            border: 1px solid #334155;
            border-radius: 8px;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 600;
        }
        QPushButton:hover { background: rgba(59, 130, 246, 0.1); border-color: #3b82f6; color: #60a5fa; }
    )");
    connect(themeToggleBtn, &QPushButton::clicked, this, &DashboardWidget::themeToggled);
    headerRow->addWidget(themeToggleBtn);

    // Sort button
    m_sortButton = new QPushButton("⇕ Newest", this);
    m_sortButton->setObjectName("dashboardPillButton");
    m_sortButton->setCursor(Qt::PointingHandCursor);
    m_sortButton->setStyleSheet(R"(
        QPushButton {
            background: #1e293b;
            color: #f1f5f9;
            border: 1px solid #334155;
            border-radius: 20px;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 500;
        }
        QPushButton:hover {
            border-color: #3b82f6;
        }
        QPushButton::menu-indicator { width: 0; }
    )");

    auto* sortMenu = new QMenu(this);
    sortMenu->setStyleSheet(R"(
        QMenu {
            background: #1e293b;
            border: 1px solid #334155;
            border-radius: 12px;
            padding: 6px;
        }
        QMenu::item {
            padding: 8px 16px;
            color: #f1f5f9;
            border-radius: 8px;
            font-size: 14px;
        }
        QMenu::item:selected {
            background: #3b82f6;
        }
    )");

    auto addSortAction = [&](const QString& label, const QString& key) {
        auto* action = sortMenu->addAction(label);
        connect(action, &QAction::triggered, this, [this, key, label]() {
            onSortChanged(key);
            m_sortButton->setText("⇕ " + label);
        });
    };
    addSortAction("Newest", "newest");
    addSortAction("Oldest", "oldest");
    addSortAction("Name (A-Z)", "name-asc");
    addSortAction("Name (Z-A)", "name-desc");
    addSortAction("Size (Largest)", "size-desc");
    addSortAction("Size (Smallest)", "size-asc");

    m_sortButton->setMenu(sortMenu);
    headerRow->addWidget(m_sortButton);

    // New Folder button
    auto* newFolderBtn = new QPushButton("+ New Folder", this);
    newFolderBtn->setObjectName("dashboardPillButton");
    newFolderBtn->setCursor(Qt::PointingHandCursor);
    newFolderBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b;
            color: #3b82f6;
            border: 1px solid #334155;
            border-radius: 20px;
            padding: 8px 20px;
            font-size: 14px;
            font-weight: 600;
        }
        QPushButton:hover {
            border-color: #3b82f6;
            background: rgba(59, 130, 246, 0.1);
        }
    )");
    connect(newFolderBtn, &QPushButton::clicked, this, &DashboardWidget::onNewFolder);
    headerRow->addWidget(newFolderBtn);

    // Add Files button
    auto* addFilesBtn = new QPushButton("⬆ Add Files", this);
    addFilesBtn->setObjectName("dashboardPrimaryButton");
    addFilesBtn->setCursor(Qt::PointingHandCursor);
    addFilesBtn->setStyleSheet(R"(
        QPushButton {
            background: #3b82f6;
            color: white;
            border: none;
            border-radius: 20px;
            padding: 8px 20px;
            font-size: 14px;
            font-weight: 600;
        }
        QPushButton:hover {
            background: #2563eb;
        }
    )");
    connect(addFilesBtn, &QPushButton::clicked, this, &DashboardWidget::onAddFiles);
    headerRow->addWidget(addFilesBtn);

    m_mainLayout->addLayout(headerRow);

    // === BREADCRUMB ===
    m_breadcrumb = new Breadcrumb(this);
    connect(m_breadcrumb, &Breadcrumb::navigated, this, &DashboardWidget::onNavigate);
    m_mainLayout->addWidget(m_breadcrumb);

    // === SELECTION BAR ===
    m_selectionBar = new QWidget(this);
    m_selectionBar->setStyleSheet(R"(
        background: rgba(59, 130, 246, 0.1);
        border: 1px solid #3b82f6;
        border-radius: 12px;
    )");
    m_selectionBar->setVisible(false);

    auto* selBarLayout = new QHBoxLayout(m_selectionBar);
    selBarLayout->setContentsMargins(20, 10, 20, 10);

    m_selectionLabel = new QLabel("0 item(s) selected", m_selectionBar);
    m_selectionLabel->setStyleSheet("color: #3b82f6; font-weight: 600; font-size: 14px; border: none; background: transparent;");
    selBarLayout->addWidget(m_selectionLabel);

    auto* clearSelBtn = new QPushButton("Clear", m_selectionBar);
    clearSelBtn->setCursor(Qt::PointingHandCursor);
    clearSelBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #3b82f6;
            border: 1px solid #3b82f6;
            padding: 4px 12px;
            border-radius: 14px;
            font-size: 13px;
            font-weight: 600;
        }
        QPushButton:hover { background: rgba(59,130,246,0.1); }
    )");
    connect(clearSelBtn, &QPushButton::clicked, this, [this]() {
        m_selectedIds.clear();
        updateSelectionBar();
        refreshView();
    });
    selBarLayout->addWidget(clearSelBtn);

    selBarLayout->addStretch();

    auto* deleteSelBtn = new QPushButton("🗑 Delete Selected", m_selectionBar);
    deleteSelBtn->setCursor(Qt::PointingHandCursor);
    deleteSelBtn->setStyleSheet(R"(
        QPushButton {
            background: #ef4444;
            color: white;
            border: none;
            padding: 8px 16px;
            border-radius: 8px;
            font-weight: 600;
            font-size: 13px;
        }
        QPushButton:hover { background: #dc2626; }
    )");
    connect(deleteSelBtn, &QPushButton::clicked, this, &DashboardWidget::onDeleteSelected);
    selBarLayout->addWidget(deleteSelBtn);

    m_mainLayout->addWidget(m_selectionBar);

    // === FOLDERS SECTION ===
    m_foldersSection = new QWidget(this);
    auto* foldersSectionLayout = new QVBoxLayout(m_foldersSection);
    foldersSectionLayout->setContentsMargins(0, 0, 0, 0);
    foldersSectionLayout->setSpacing(16);

    auto* foldersLabel = new QLabel("Folders", m_foldersSection);
    foldersLabel->setStyleSheet("color: #f1f5f9; font-size: 18px; font-weight: 600;");
    foldersLabel->setObjectName("sectionLabel");
    foldersSectionLayout->addWidget(foldersLabel);

    m_foldersGrid = new QGridLayout();
    m_foldersGrid->setHorizontalSpacing(20);
    m_foldersGrid->setVerticalSpacing(20);
    m_foldersGrid->setContentsMargins(0, 0, 0, 0);
    foldersSectionLayout->addLayout(m_foldersGrid);

    m_mainLayout->addWidget(m_foldersSection);

    // === FILES SECTION ===
    m_filesSection = new QWidget(this);
    auto* filesSectionLayout = new QVBoxLayout(m_filesSection);
    filesSectionLayout->setContentsMargins(0, 0, 0, 0);
    filesSectionLayout->setSpacing(16);

    auto* filesLabel = new QLabel("Files", m_filesSection);
    filesLabel->setStyleSheet("color: #f1f5f9; font-size: 18px; font-weight: 600;");
    filesLabel->setObjectName("sectionLabel");
    filesSectionLayout->addWidget(filesLabel);

    m_filesGrid = new QGridLayout();
    m_filesGrid->setHorizontalSpacing(20);
    m_filesGrid->setVerticalSpacing(20);
    m_filesGrid->setContentsMargins(0, 0, 0, 0);
    filesSectionLayout->addLayout(m_filesGrid);

    m_mainLayout->addWidget(m_filesSection);

    // === EMPTY STATE ===
    m_emptyState = new QWidget(this);
    m_emptyState->setFixedHeight(300);
    auto* emptyLayout = new QVBoxLayout(m_emptyState);
    emptyLayout->setAlignment(Qt::AlignCenter);

    auto* emptyIcon = new QLabel("📁", m_emptyState);
    emptyIcon->setStyleSheet("font-size: 64px; color: #334155;");
    emptyIcon->setAlignment(Qt::AlignCenter);
    emptyLayout->addWidget(emptyIcon);

    auto* emptyText = new QLabel("This folder is empty", m_emptyState);
    emptyText->setStyleSheet("color: #64748b; font-size: 16px; font-weight: 500;");
    emptyText->setAlignment(Qt::AlignCenter);
    emptyLayout->addWidget(emptyText);

    auto* emptyHint = new QLabel("Drag and drop files here or click \"Add Files\"", m_emptyState);
    emptyHint->setStyleSheet("color: #475569; font-size: 14px;");
    emptyHint->setAlignment(Qt::AlignCenter);
    emptyLayout->addWidget(emptyHint);

    m_mainLayout->addWidget(m_emptyState);

    m_mainLayout->addStretch();

    m_scrollArea->setWidget(m_contentWidget);
    rootLayout->addWidget(m_scrollArea);
}

void DashboardWidget::setDarkMode(bool isDark) {
    m_isDark = isDark;

    const QString pageBg = isDark ? "#0f172a" : "#f1f5f9";
    const QString surface = isDark ? "#1e293b" : "#ffffff";
    const QString border = isDark ? "#334155" : "#dbe3ee";
    const QString text = isDark ? "#f1f5f9" : "#111827";
    const QString muted = isDark ? "#94a3b8" : "#64748b";

    m_contentWidget->setStyleSheet(QString("background: %1;").arg(pageBg));
    m_scrollArea->setStyleSheet(QString(R"(
        #dashboardScroll {
            background: %1;
            border: none;
        }
        QScrollBar:vertical {
            background: %1;
            width: 8px;
            margin: 0;
        }
        QScrollBar::handle:vertical {
            background: %2;
            border-radius: 4px;
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background: %3;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0;
        }
    )").arg(pageBg, isDark ? "#334155" : "#cbd5e1", isDark ? "#475569" : "#94a3b8"));

    m_searchInput->setStyleSheet(QString(R"(
        QLineEdit {
            background: %1;
            border: 1px solid %2;
            border-radius: 16px;
            padding: 8px 16px;
            color: %3;
            font-size: 14px;
        }
        QLineEdit:focus { border-color: #3b82f6; }
    )").arg(surface, border, text));

    m_sortButton->setStyleSheet(QString(R"(
        #dashboardPillButton {
            background: %1;
            color: %2;
            border: 1px solid %3;
            border-radius: 16px;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 600;
        }
        #dashboardPillButton:hover {
            border-color: #3b82f6;
            background: %4;
        }
        QPushButton::menu-indicator { width: 0; }
    )").arg(surface, text, border, isDark ? "#26364d" : "#ffffff"));

    const QString pillStyle = QString(R"(
        #dashboardPillButton {
            background: %1;
            color: %2;
            border: 1px solid %3;
            border-radius: 16px;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 700;
        }
        #dashboardPillButton:hover {
            border-color: #3b82f6;
            background: %4;
        }
    )").arg(surface, text, border, isDark ? "#26364d" : "#ffffff");

    const QString primaryStyle = QString(R"(
        #dashboardPrimaryButton {
            background: %1;
            color: #ffffff;
            border: none;
            border-radius: 16px;
            padding: 8px 20px;
            font-size: 14px;
            font-weight: 700;
        }
        #dashboardPrimaryButton:hover { background: %2; }
    )").arg(isDark ? "#3b82f6" : "#27304d", isDark ? "#2563eb" : "#111827");

    for (auto* button : findChildren<QPushButton*>("dashboardPillButton")) {
        button->setStyleSheet(pillStyle);
    }
    for (auto* button : findChildren<QPushButton*>("dashboardPrimaryButton")) {
        button->setStyleSheet(primaryStyle);
    }

    for (auto* label : findChildren<QLabel*>("sectionLabel")) {
        label->setStyleSheet(QString("color: %1; font-size: 18px; font-weight: 700;").arg(text));
    }
    if (auto* title = findChild<QLabel*>("dashboardTitle")) {
        title->setStyleSheet(QString("color: %1; font-size: 34px; font-weight: 800;").arg(isDark ? "#3b82f6" : "#27304d"));
    }

    m_selectionBar->setStyleSheet(QString("background: %1; border: 1px solid #3b82f6; border-radius: 12px;")
        .arg(isDark ? "rgba(59, 130, 246, 0.12)" : "#eff6ff"));
    m_selectionLabel->setStyleSheet("color: #2563eb; font-weight: 700; font-size: 14px; border: none; background: transparent;");

    refreshView();
}

void DashboardWidget::refreshView() {
    auto items = getCurrentItems();

    // Separate folders and files
    QVector<std::shared_ptr<LibraryItem>> folders, files;
    for (auto& item : items) {
        if (item->isFolder()) folders.append(item);
        else files.append(item);
    }

    // Filter by search
    if (!m_searchQuery.isEmpty()) {
        auto filter = [this](QVector<std::shared_ptr<LibraryItem>>& list) {
            list.erase(std::remove_if(list.begin(), list.end(),
                [this](const std::shared_ptr<LibraryItem>& item) {
                    return !item->name.contains(m_searchQuery, Qt::CaseInsensitive);
                }), list.end());
        };
        filter(folders);
        filter(files);
    }

    // Sort
    folders = sortItems(folders);
    files = sortItems(files);

    // Clear grids
    clearGrid(m_foldersGrid);
    clearGrid(m_filesGrid);

    // Populate folders
    QVector<QWidget*> folderCards;
    for (int i = 0; i < folders.size(); i++) {
        folderCards.append(createFolderCard(folders[i], i));
    }
    addCardsToGrid(m_foldersGrid, folderCards);
    m_foldersSection->setVisible(!folders.isEmpty());

    // Populate files
    QVector<QWidget*> fileCards;
    for (int i = 0; i < files.size(); i++) {
        fileCards.append(createFileCard(files[i], folders.size() + i));
    }
    addCardsToGrid(m_filesGrid, fileCards);
    m_filesSection->setVisible(!files.isEmpty());

    // Empty state
    m_emptyState->setVisible(folders.isEmpty() && files.isEmpty());

    // Update breadcrumb
    updateBreadcrumb();
    updateSelectionBar();
}

void DashboardWidget::addCardsToGrid(QGridLayout* grid, const QVector<QWidget*>& cards) {
    const int cardWidth = 220;
    const int gap = 20;
    const int viewportWidth = qMax(m_scrollArea->viewport()->width(), width());
    const int horizontalMargins = m_mainLayout->contentsMargins().left() + m_mainLayout->contentsMargins().right();
    const int available = qMax(cardWidth, viewportWidth - horizontalMargins);
    const int columns = qMax(1, (available + gap) / (cardWidth + gap));

    for (int i = 0; i < cards.size(); ++i) {
        grid->addWidget(cards[i], i / columns, i % columns, Qt::AlignLeft | Qt::AlignTop);
    }
    grid->setColumnStretch(columns, 1);
}

void DashboardWidget::clearGrid(QGridLayout* grid) {
    QLayoutItem* item;
    while ((item = grid->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->removeEventFilter(this);
            item->widget()->setParent(nullptr);
            delete item->widget();
        }
        delete item;
    }
    for (int i = 0; i < 40; ++i) {
        grid->setColumnStretch(i, 0);
    }
}

QString DashboardWidget::cardStyle(bool isSelected) const {
    const QString bg = m_isDark ? "#1e293b" : "#ffffff";
    const QString border = isSelected ? "#3b82f6" : (m_isDark ? "#334155" : "#dbe3ee");
    const QString borderWidth = isSelected ? "2px" : "1px";
    return QString(R"(
        QWidget {
            background: %1;
            border: %2 solid %3;
            border-radius: 14px;
        }
    )").arg(bg, borderWidth, border);
}

QString DashboardWidget::separatorStyle() const {
    return QString("background: %1; border: none;").arg(m_isDark ? "#334155" : "#dbe3ee");
}

QString DashboardWidget::primaryTextStyle(int fontSize) const {
    return QString("color: %1; font-size: %2px; font-weight: 700; border: none; background: transparent;")
        .arg(m_isDark ? "#f1f5f9" : "#0f172a")
        .arg(fontSize);
}

QVector<std::shared_ptr<LibraryItem>> DashboardWidget::getCurrentItems() {
    if (m_currentFolderId.isEmpty()) {
        return m_libraryMgr->rootItems();
    }
    auto folder = m_libraryMgr->findItem(m_currentFolderId);
    if (folder && folder->isFolder()) {
        return folder->children;
    }
    return {};
}

QVector<std::shared_ptr<LibraryItem>> DashboardWidget::sortItems(QVector<std::shared_ptr<LibraryItem>> items) {
    std::sort(items.begin(), items.end(), [this](const auto& a, const auto& b) {
        if (m_sortKey == "name-asc") return a->name.toLower() < b->name.toLower();
        if (m_sortKey == "name-desc") return a->name.toLower() > b->name.toLower();
        if (m_sortKey == "size-desc") return a->size > b->size;
        if (m_sortKey == "size-asc") return a->size < b->size;
        if (m_sortKey == "oldest") return a->timestamp < b->timestamp;
        return a->timestamp > b->timestamp; // newest default
    });
    return items;
}

QWidget* DashboardWidget::createFolderCard(std::shared_ptr<LibraryItem> folder, int index) {
    bool isSelected = m_selectedIds.contains(folder->id);

    auto* card = new QWidget();
    card->setFixedSize(220, 140);
    card->setCursor(Qt::PointingHandCursor);
    card->setProperty("itemId", folder->id);
    card->setProperty("itemIndex", index);

    card->setStyleSheet(cardStyle(isSelected));

    auto* shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(isSelected ? 20 : 10);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(15, 23, 42, isSelected ? 70 : (m_isDark ? 45 : 28)));
    card->setGraphicsEffect(shadow);

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(8);

    // Top row: icon + count + delete
    auto* topRow = new QHBoxLayout();
    auto* folderIcon = new QLabel("📁", card);
    folderIcon->setStyleSheet(QString("font-size: 28px; color: %1; border: none; background: transparent;").arg(m_isDark ? "#f1f5f9" : "#27304d"));
    topRow->addWidget(folderIcon);
    topRow->addStretch();

    auto* countBadge = new QLabel(QString("%1 items").arg(folder->childCount()), card);
    countBadge->setStyleSheet(QString("background: %1; color: %2; font-size: 11px; font-weight: 700; padding: 2px 8px; border-radius: 10px;")
        .arg(m_isDark ? "#334155" : "#f1f5f9", m_isDark ? "#94a3b8" : "#64748b"));
    topRow->addWidget(countBadge);

    auto* deleteBtn = new QPushButton("🗑", card);
    deleteBtn->setFixedSize(24, 24);
    deleteBtn->setCursor(Qt::PointingHandCursor);
    deleteBtn->setStyleSheet("QPushButton { background: transparent; color: #ef4444; border: none; font-size: 14px; } QPushButton:hover { background: rgba(239,68,68,0.1); border-radius: 12px; }");
    connect(deleteBtn, &QPushButton::clicked, this, [this, folder]() {
        if (ConfirmDialog::confirm(this, "Delete Folder?",
            QString("Are you sure you want to delete \"%1\" and all its contents?").arg(folder->name))) {
            m_libraryMgr->removeItem(folder->id);
        }
    });
    topRow->addWidget(deleteBtn);
    layout->addLayout(topRow);

    // Separator
    auto* sep = new QWidget(card);
    sep->setFixedHeight(1);
    sep->setStyleSheet(separatorStyle());
    layout->addWidget(sep);

    // Name row
    auto* nameRow = new QHBoxLayout();
    auto* nameLabel = new QLabel(folder->name, card);
    nameLabel->setStyleSheet(primaryTextStyle(15));
    nameLabel->setWordWrap(false);
    nameLabel->setMaximumWidth(150);
    nameRow->addWidget(nameLabel);
    nameRow->addStretch();

    auto* renameBtn = new QPushButton("✏", card);
    renameBtn->setFixedSize(20, 20);
    renameBtn->setCursor(Qt::PointingHandCursor);
    renameBtn->setStyleSheet(QString("QPushButton { background: transparent; color: %1; border: none; font-size: 12px; } QPushButton:hover { color: #3b82f6; }").arg(m_isDark ? "#94a3b8" : "#64748b"));
    connect(renameBtn, &QPushButton::clicked, this, [this, folder]() {
        bool ok;
        QString newName = InputDialog::getText(this, "Rename Folder", "New name:", folder->name, &ok);
        if (ok && !newName.trimmed().isEmpty()) {
            m_libraryMgr->renameItem(folder->id, newName.trimmed());
        }
    });
    nameRow->addWidget(renameBtn);
    layout->addLayout(nameRow);

    // Click handler - install event filter
    card->installEventFilter(this);

    // Use lambda for mouse press
    card->setProperty("isFile", false);

    return card;
}

QWidget* DashboardWidget::createFileCard(std::shared_ptr<LibraryItem> file, int index) {
    bool isSelected = m_selectedIds.contains(file->id);

    auto* card = new QWidget();
    card->setFixedSize(220, 140);
    card->setCursor(Qt::PointingHandCursor);
    card->setProperty("itemId", file->id);
    card->setProperty("itemIndex", index);
    card->setProperty("filePath", file->path);
    card->setProperty("isFile", true);

    card->setStyleSheet(cardStyle(isSelected));

    auto* shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(isSelected ? 20 : 10);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(15, 23, 42, isSelected ? 70 : (m_isDark ? 45 : 28)));
    card->setGraphicsEffect(shadow);

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(8);

    // Icon
    QString iconColor = getFileIconColor(file->name);
    QString iconText = getFileIconText(file->name);
    auto* fileIcon = new QLabel(iconText, card);
    fileIcon->setStyleSheet(QString("font-size: 28px; color: %1; border: none; background: transparent;").arg(iconColor));
    layout->addWidget(fileIcon);

    // Separator
    auto* sep = new QWidget(card);
    sep->setFixedHeight(1);
    sep->setStyleSheet(separatorStyle());
    layout->addWidget(sep);

    // Name row
    auto* nameRow = new QHBoxLayout();
    auto* nameLabel = new QLabel(file->name, card);
    nameLabel->setStyleSheet(primaryTextStyle(13));
    nameLabel->setWordWrap(false);
    nameLabel->setMaximumWidth(130);
    nameRow->addWidget(nameLabel);
    nameRow->addStretch();

    auto* renameBtn = new QPushButton("✏", card);
    renameBtn->setFixedSize(20, 20);
    renameBtn->setCursor(Qt::PointingHandCursor);
    renameBtn->setStyleSheet(QString("QPushButton { background: transparent; color: %1; border: none; font-size: 12px; } QPushButton:hover { color: #3b82f6; }").arg(m_isDark ? "#94a3b8" : "#64748b"));
    connect(renameBtn, &QPushButton::clicked, this, [this, file]() {
        bool ok;
        QString newName = InputDialog::getText(this, "Rename File", "New name:", file->name, &ok);
        if (ok && !newName.trimmed().isEmpty()) {
            m_libraryMgr->renameItem(file->id, newName.trimmed());
        }
    });
    nameRow->addWidget(renameBtn);

    auto* deleteBtn = new QPushButton("🗑", card);
    deleteBtn->setFixedSize(20, 20);
    deleteBtn->setCursor(Qt::PointingHandCursor);
    deleteBtn->setStyleSheet("QPushButton { background: transparent; color: #ef4444; border: none; font-size: 12px; } QPushButton:hover { color: #dc2626; }");
    connect(deleteBtn, &QPushButton::clicked, this, [this, file]() {
        if (ConfirmDialog::confirm(this, "Delete File?",
            QString("Are you sure you want to remove \"%1\"?").arg(file->name))) {
            m_libraryMgr->removeItem(file->id);
        }
    });
    nameRow->addWidget(deleteBtn);
    layout->addLayout(nameRow);

    // Install event filter for clicks
    card->installEventFilter(this);

    return card;
}

void DashboardWidget::handleItemClick(QMouseEvent* event, const QString& id, int index, bool isFile) {
    if (event->modifiers() & Qt::ControlModifier) {
        if (m_selectedIds.contains(id))
            m_selectedIds.remove(id);
        else
            m_selectedIds.insert(id);
        m_lastClickedIndex = index;
    } else if (event->modifiers() & Qt::ShiftModifier && m_lastClickedIndex >= 0) {
        // Range select
        auto items = getCurrentItems();
        QVector<std::shared_ptr<LibraryItem>> folders, files;
        for (auto& item : items) {
            if (item->isFolder()) folders.append(item);
            else files.append(item);
        }
        folders = sortItems(folders);
        files = sortItems(files);

        QVector<std::shared_ptr<LibraryItem>> allItems;
        allItems.append(folders);
        allItems.append(files);

        int start = qMin(m_lastClickedIndex, index);
        int end = qMax(m_lastClickedIndex, index);

        for (int i = start; i <= end && i < allItems.size(); i++) {
            m_selectedIds.insert(allItems[i]->id);
        }
    } else {
        m_selectedIds.clear();
        m_selectedIds.insert(id);
        m_lastClickedIndex = index;

        if (isFile) {
            auto item = m_libraryMgr->findItem(id);
            if (item) {
                emit fileOpened(id, item->path);
                return;
            }
        } else {
            // Navigate into folder
            m_currentFolderId = id;
            m_selectedIds.clear();
            refreshView();
            return;
        }
    }

    updateSelectionBar();
    refreshView();
}

void DashboardWidget::updateBreadcrumb() {
    auto path = buildPath();
    m_breadcrumb->setPath(path);
}

QVector<QPair<QString, QString>> DashboardWidget::buildPath() {
    QVector<QPair<QString, QString>> path;
    path.append(QPair<QString,QString>(QString(), QStringLiteral("Home")));

    if (!m_currentFolderId.isEmpty()) {
        // Build path from root to current folder
        std::function<bool(const QVector<std::shared_ptr<LibraryItem>>&, QVector<QPair<QString,QString>>&)> findPath;
        findPath = [&](const QVector<std::shared_ptr<LibraryItem>>& items,
                      QVector<QPair<QString,QString>>& currentPath) -> bool {
            for (const auto& item : items) {
                if (item->id == m_currentFolderId) {
                    currentPath.append(QPair<QString,QString>(item->id, item->name));
                    return true;
                }
                if (item->isFolder()) {
                    currentPath.append(QPair<QString,QString>(item->id, item->name));
                    if (findPath(item->children, currentPath)) return true;
                    currentPath.removeLast();
                }
            }
            return false;
        };

        QVector<QPair<QString,QString>> folderPath;
        findPath(m_libraryMgr->rootItems(), folderPath);
        path.append(folderPath);
    }

    return path;
}

void DashboardWidget::updateSelectionBar() {
    if (m_selectedIds.size() > 1) {
        m_selectionBar->setVisible(true);
        m_selectionLabel->setText(QString("%1 item(s) selected").arg(m_selectedIds.size()));
    } else {
        m_selectionBar->setVisible(false);
    }
}

void DashboardWidget::onLibraryChanged() {
    refreshView();
}

void DashboardWidget::onNavigate(const QString& folderId) {
    m_currentFolderId = folderId;
    m_selectedIds.clear();
    refreshView();
}

void DashboardWidget::onAddFiles() {
    QStringList files = QFileDialog::getOpenFileNames(
        this, "Add 3D Model Files", QString(),
        "3D Models (*.stl *.3dm *.obj *.fbx *.gltf *.glb *.ply *.step *.iges);;STL Files (*.stl);;3DM Files (*.3dm);;All Files (*)");

    for (const auto& file : files) {
        m_libraryMgr->addFile(m_currentFolderId, file);
    }
}

void DashboardWidget::onNewFolder() {
    bool ok;
    QString name = InputDialog::getText(this, "New Folder", "Folder name:", "", &ok);
    if (ok && !name.trimmed().isEmpty()) {
        m_libraryMgr->addFolder(m_currentFolderId, name.trimmed());
    }
}

void DashboardWidget::onDeleteSelected() {
    if (m_selectedIds.isEmpty()) return;

    if (ConfirmDialog::confirm(this, "Delete Selected?",
        QString("Are you sure you want to delete %1 item(s)? This cannot be undone.").arg(m_selectedIds.size()))) {
        m_libraryMgr->removeItems(m_selectedIds.values());
        m_selectedIds.clear();
    }
}

void DashboardWidget::onSortChanged(const QString& sortKey) {
    m_sortKey = sortKey;
    refreshView();
}

QString DashboardWidget::getFileIconColor(const QString& filename) {
    QString ext = filename.section('.', -1).toLower();
    if (ext == "stl") return "#10b981";
    if (ext == "3dm") return "#3b82f6";
    if (ext == "obj") return "#f59e0b";
    if (ext == "fbx") return "#8b5cf6";
    if (ext == "gltf" || ext == "glb") return "#ec4899";
    return "#3b82f6";
}

QString DashboardWidget::getFileIconText(const QString& filename) {
    QString ext = filename.section('.', -1).toLower();
    if (ext == "stl") return "🔷";
    if (ext == "3dm") return "💎";
    if (ext == "obj") return "📐";
    if (ext == "fbx") return "🎬";
    return "📄";
}

// Override eventFilter to handle card clicks with modifier keys
bool DashboardWidget::eventFilter(QObject* obj, QEvent* event) {
    if (event->type() == QEvent::MouseButtonPress) {
        auto* mouseEvent = static_cast<QMouseEvent*>(event);
        auto* widget = qobject_cast<QWidget*>(obj);
        if (widget && mouseEvent->button() == Qt::LeftButton) {
            QString id = widget->property("itemId").toString();
            int index = widget->property("itemIndex").toInt();
            bool isFile = widget->property("isFile").toBool();
            if (!id.isEmpty()) {
                handleItemClick(mouseEvent, id, index, isFile);
                return true;
            }
        }
    }
    return QWidget::eventFilter(obj, event);
}

void DashboardWidget::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    refreshView();
}

// Handle drag and drop
void DashboardWidget::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void DashboardWidget::dropEvent(QDropEvent* event) {
    for (const QUrl& url : event->mimeData()->urls()) {
        QString path = url.toLocalFile();
        if (!path.isEmpty()) {
            m_libraryMgr->addFile(m_currentFolderId, path);
        }
    }
}
