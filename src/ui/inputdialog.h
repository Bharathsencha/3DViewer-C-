#pragma once
#include <QDialog>
#include <QString>
#include <QLineEdit>
#include <QLabel>

class InputDialog : public QDialog {
    Q_OBJECT
public:
    explicit InputDialog(QWidget* parent = nullptr, const QString& title = "", const QString& label = "", const QString& text = "");
    
    static QString getText(QWidget* parent, const QString& title, const QString& label, const QString& text, bool* ok = nullptr);

private:
    QLineEdit* m_lineEdit;
};
