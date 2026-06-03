#include "mainwindow.h"
#include "dashboard/dashboardwidget.h"
#include "viewer/viewerwidget.h"
#include "sidebar/sidebarwidget.h"
#include "library/librarymanager.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("3D Viewer");
    setMinimumSize(1024, 700);

    m_libraryMgr = new LibraryManager(this);
    m_libraryMgr->load();

    setupUI();
    m_isDark = false;
    applyTheme();
    showMaximized();
}

MainWindow::~MainWindow() {
    m_libraryMgr->save();
}

void MainWindow::setupUI() {
    m_stack = new QStackedWidget(this);
    setCentralWidget(m_stack);

    // === DASHBOARD PAGE ===
    m_dashboardPage = new QWidget();
    auto* dashLayout = new QVBoxLayout(m_dashboardPage);
    dashLayout->setContentsMargins(0, 0, 0, 0);
    dashLayout->setSpacing(0);

    m_dashboard = new DashboardWidget(m_libraryMgr, m_dashboardPage);
    dashLayout->addWidget(m_dashboard);

    connect(m_dashboard, &DashboardWidget::fileOpened, this, &MainWindow::showViewer);
    connect(m_dashboard, &DashboardWidget::themeToggled, this, &MainWindow::toggleTheme);

    m_stack->addWidget(m_dashboardPage);

    // === VIEWER PAGE ===
    m_viewerPage = new QWidget();
    auto* viewerLayout = new QVBoxLayout(m_viewerPage);
    viewerLayout->setContentsMargins(0, 0, 0, 0);
    viewerLayout->setSpacing(0);

    // Top bar with back button and file name
    m_viewerTopBar = new QWidget(m_viewerPage);
    m_viewerTopBar->setObjectName("viewerTopBar");
    m_viewerTopBar->setFixedHeight(48);

    auto* topLayout = new QHBoxLayout(m_viewerTopBar);
    topLayout->setContentsMargins(16, 0, 16, 0);
    topLayout->setSpacing(16);

    m_backButton = new QPushButton("← Back to Dashboard", m_viewerTopBar);
    m_backButton->setObjectName("viewerBackButton");
    m_backButton->setCursor(Qt::PointingHandCursor);
    m_backButton->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #60a5fa;
            border: none;
            font-size: 14px;
            font-weight: 600;
            padding: 8px 16px;
            border-radius: 8px;
        }
        QPushButton:hover {
            background: rgba(59, 130, 246, 0.1);
        }
    )");
    connect(m_backButton, &QPushButton::clicked, this, &MainWindow::showDashboard);
    topLayout->addWidget(m_backButton);

    m_fileNameLabel = new QLabel("", m_viewerTopBar);
    m_fileNameLabel->setObjectName("viewerFileName");
    m_fileNameLabel->setStyleSheet("color: #f1f5f9; font-size: 14px; font-weight: 600;");
    topLayout->addWidget(m_fileNameLabel);

    topLayout->addStretch();

    m_viewerThemeButton = new QPushButton("☀️ Theme", m_viewerTopBar);
    m_viewerThemeButton->setObjectName("viewerThemeButton");
    m_viewerThemeButton->setCursor(Qt::PointingHandCursor);
    m_viewerThemeButton->setStyleSheet(R"(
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
    connect(m_viewerThemeButton, &QPushButton::clicked, this, &MainWindow::toggleTheme);
    topLayout->addWidget(m_viewerThemeButton);

    viewerLayout->addWidget(m_viewerTopBar);

    // Content area: sidebar + viewer
    auto* contentWidget = new QWidget(m_viewerPage);
    auto* contentLayout = new QHBoxLayout(contentWidget);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    m_sidebar = new SidebarWidget(contentWidget);
    m_sidebar->setContentsMargins(12, 12, 6, 12);
    contentLayout->addWidget(m_sidebar);

    m_viewer = new ViewerWidget(contentWidget);
    contentLayout->addWidget(m_viewer, 1);

    connect(m_sidebar, &SidebarWidget::fileSelected, this, &MainWindow::onSidebarFileSelected);
    connect(m_libraryMgr, &LibraryManager::libraryChanged, this, [this]() {
        m_sidebar->setLibrary(m_libraryMgr->rootItems());
    });

    viewerLayout->addWidget(contentWidget, 1);

    m_stack->addWidget(m_viewerPage);

    // Start on dashboard
    m_stack->setCurrentWidget(m_dashboardPage);
}

void MainWindow::applyTheme() {
    const QString appBg = m_isDark ? "#0f172a" : "#f1f5f9";
    const QString surface = m_isDark ? "#1e293b" : "#ffffff";
    const QString border = m_isDark ? "#334155" : "#dbe3ee";
    const QString text = m_isDark ? "#f1f5f9" : "#111827";
    const QString muted = m_isDark ? "#94a3b8" : "#64748b";
    const QString accent = m_isDark ? "#60a5fa" : "#27304d";

    setStyleSheet(QString(R"(
        QMainWindow {
            background: %1;
        }
        * {
            font-family: 'Inter', 'Segoe UI', 'Roboto', sans-serif;
        }
        #viewerTopBar {
            background: %2;
            border-bottom: 1px solid %3;
        }
        #viewerBackButton {
            background: transparent;
            color: %6;
            border: none;
            font-size: 14px;
            font-weight: 700;
            padding: 8px 10px;
            border-radius: 8px;
        }
        #viewerBackButton:hover {
            background: rgba(59, 130, 246, 0.1);
        }
        #viewerFileName {
            color: %4;
            font-size: 14px;
            font-weight: 700;
        }
        #viewerThemeButton {
            background: %2;
            color: %4;
            border: 1px solid %3;
            border-radius: 8px;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 700;
        }
        #viewerThemeButton:hover {
            border-color: #3b82f6;
            background: rgba(59, 130, 246, 0.1);
        }
        QToolTip {
            background: %2;
            color: %4;
            border: 1px solid %3;
            border-radius: 6px;
            padding: 4px 8px;
            font-size: 12px;
        }
        QInputDialog, QDialog {
            background: %2;
            color: %4;
        }
        QInputDialog QLineEdit {
            background: %1;
            color: %4;
            border: 1px solid %3;
            border-radius: 8px;
            padding: 8px;
        }
        QInputDialog QPushButton {
            background: #3b82f6;
            color: white;
            border: none;
            padding: 6px 16px;
            border-radius: 6px;
            font-weight: 600;
        }
        QInputDialog QPushButton:hover {
            background: #2563eb;
        }
        QInputDialog QLabel, QDialog QLabel {
            color: %4;
        }
        QFileDialog {
            background: %2;
            color: %4;
        }
    )").arg(appBg, surface, border, text, muted, accent));

    if (m_dashboard) m_dashboard->setDarkMode(m_isDark);
    if (m_sidebar) m_sidebar->setDarkMode(m_isDark);
    if (m_viewer) m_viewer->setDarkMode(m_isDark);

    if (m_viewerTopBar) {
        m_viewerTopBar->setStyleSheet(QString("background: %1; border-bottom: 1px solid %2;")
            .arg(surface, border));
    }
    if (m_backButton) {
        m_backButton->setStyleSheet(QString(R"(
            QPushButton {
                background: transparent;
                color: %1;
                border: none;
                font-size: 14px;
                font-weight: 700;
                padding: 8px 10px;
                border-radius: 8px;
            }
            QPushButton:hover { background: rgba(59, 130, 246, 0.10); }
        )").arg(accent));
    }
    if (m_fileNameLabel) {
        m_fileNameLabel->setStyleSheet(QString("color: %1; font-size: 14px; font-weight: 700;")
            .arg(text));
    }
    if (m_viewerThemeButton) {
        m_viewerThemeButton->setStyleSheet(QString(R"(
            QPushButton {
                background: %1;
                color: %2;
                border: 1px solid %3;
                border-radius: 8px;
                padding: 8px 16px;
                font-size: 14px;
                font-weight: 700;
            }
            QPushButton:hover {
                border-color: #3b82f6;
                background: rgba(59, 130, 246, 0.10);
            }
        )").arg(surface, text, border));
    }
}

void MainWindow::showDashboard() {
    m_stack->setCurrentWidget(m_dashboardPage);
    setWindowTitle("3D Viewer");
}

void MainWindow::showViewer(const QString& id, const QString& path) {
    m_viewer->loadFile(path);
    m_fileNameLabel->setText(m_viewer->currentFileName());
    m_sidebar->setLibrary(m_libraryMgr->rootItems());
    m_sidebar->setActiveFile(id);

    m_stack->setCurrentWidget(m_viewerPage);
    setWindowTitle("3D Viewer - " + m_viewer->currentFileName());
}

void MainWindow::onSidebarFileSelected(const QString& id, const QString& path) {
    m_viewer->loadFile(path);
    m_fileNameLabel->setText(m_viewer->currentFileName());
    m_sidebar->setActiveFile(id);
    setWindowTitle("3D Viewer - " + m_viewer->currentFileName());
}

void MainWindow::toggleTheme() {
    m_isDark = !m_isDark;
    applyTheme();
}
