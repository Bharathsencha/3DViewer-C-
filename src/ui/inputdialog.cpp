#include "inputdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

InputDialog::InputDialog(QWidget* parent, const QString& title, const QString& label, const QString& text)
    : QDialog(parent)
{
    setWindowTitle(title);
    setFixedSize(360, 160);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);

    auto* container = new QWidget(this);
    container->setStyleSheet(R"(
        QWidget {
            background: #1e293b;
            border: 1px solid #334155;
            border-radius: 12px;
        }
    )");
    auto* layout = new QVBoxLayout(container);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);

    auto* titleLabel = new QLabel(title, container);
    titleLabel->setStyleSheet("color: #f1f5f9; font-size: 18px; font-weight: 600; border: none;");
    layout->addWidget(titleLabel);

    auto* msgLabel = new QLabel(label, container);
    msgLabel->setStyleSheet("color: #94a3b8; font-size: 14px; border: none;");
    layout->addWidget(msgLabel);

    m_lineEdit = new QLineEdit(text, container);
    m_lineEdit->setStyleSheet(R"(
        QLineEdit {
            background: #0f172a;
            color: #f1f5f9;
            border: 1px solid #334155;
            border-radius: 8px;
            padding: 8px 12px;
            font-size: 14px;
        }
        QLineEdit:focus {
            border-color: #3b82f6;
        }
    )");
    layout->addWidget(m_lineEdit);

    auto* btnLayout = new QHBoxLayout();
    btnLayout->addStretch();

    auto* cancelBtn = new QPushButton("Cancel", container);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #94a3b8;
            border: none;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 600;
        }
        QPushButton:hover { color: #f1f5f9; }
    )");
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnLayout->addWidget(cancelBtn);

    auto* okBtn = new QPushButton("OK", container);
    okBtn->setCursor(Qt::PointingHandCursor);
    okBtn->setStyleSheet(R"(
        QPushButton {
            background: #3b82f6;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 8px 24px;
            font-size: 14px;
            font-weight: 600;
        }
        QPushButton:hover { background: #2563eb; }
    )");
    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    btnLayout->addWidget(okBtn);

    layout->addLayout(btnLayout);
    rootLayout->addWidget(container);
}

QString InputDialog::getText(QWidget* parent, const QString& title, const QString& label, const QString& text, bool* ok) {
    InputDialog dlg(parent, title, label, text);
    int result = dlg.exec();
    if (ok) *ok = (result == QDialog::Accepted);
    if (result == QDialog::Accepted) return dlg.m_lineEdit->text();
    return QString();
}
