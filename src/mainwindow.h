#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>

class DashboardWidget;
class ViewerWidget;
class SidebarWidget;
class LibraryManager;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void showDashboard();
    void showViewer(const QString& id, const QString& path);
    void onSidebarFileSelected(const QString& id, const QString& path);
    void toggleTheme();

private:
    void setupUI();
    void applyTheme();

    QStackedWidget* m_stack;

    // Dashboard view
    QWidget* m_dashboardPage;
    DashboardWidget* m_dashboard;

    // Viewer view
    QWidget* m_viewerPage;
    ViewerWidget* m_viewer;
    SidebarWidget* m_sidebar;
    QWidget* m_viewerTopBar;
    QPushButton* m_backButton;
    QPushButton* m_viewerThemeButton;
    QLabel* m_fileNameLabel;

    LibraryManager* m_libraryMgr;
    bool m_isDark = true;
};
