#pragma once
#include <QDialog>
#include <QLabel>
#include <QPushButton>

class ConfirmDialog : public QDialog {
    Q_OBJECT

public:
    explicit ConfirmDialog(const QString& title, const QString& message,
                          const QString& confirmText = "Delete",
                          QWidget* parent = nullptr);

    static bool confirm(QWidget* parent, const QString& title, const QString& message,
                       const QString& confirmText = "Delete");
};
