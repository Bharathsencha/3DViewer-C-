#include "confirmdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsDropShadowEffect>

ConfirmDialog::ConfirmDialog(const QString& title, const QString& message,
                             const QString& confirmText, QWidget* parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setModal(true);
    setFixedWidth(380);

    auto* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(20, 20, 20, 20);

    auto* card = new QWidget(this);
    card->setObjectName("confirmCard");
    card->setStyleSheet(R"(
        #confirmCard {
            background: #1e293b;
            border: 1px solid #334155;
            border-radius: 16px;
        }
    )");

    // Shadow effect
    auto* shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(30);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 120));
    card->setGraphicsEffect(shadow);

    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(24, 24, 24, 24);
    cardLayout->setSpacing(16);

    auto* titleLabel = new QLabel(title, card);
    titleLabel->setStyleSheet("color: #f1f5f9; font-size: 18px; font-weight: 700;");
    cardLayout->addWidget(titleLabel);

    auto* msgLabel = new QLabel(message, card);
    msgLabel->setWordWrap(true);
    msgLabel->setStyleSheet("color: #94a3b8; font-size: 14px; line-height: 1.5;");
    cardLayout->addWidget(msgLabel);

    auto* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(8);
    btnLayout->addStretch();

    auto* cancelBtn = new QPushButton("Cancel", card);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #94a3b8;
            border: none;
            padding: 8px 16px;
            font-size: 14px;
            font-weight: 600;
            border-radius: 8px;
        }
        QPushButton:hover {
            background: #334155;
            color: #f1f5f9;
        }
    )");
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    auto* confirmBtn = new QPushButton(confirmText, card);
    confirmBtn->setCursor(Qt::PointingHandCursor);
    confirmBtn->setStyleSheet(R"(
        QPushButton {
            background: #ef4444;
            color: white;
            border: none;
            padding: 8px 20px;
            font-size: 14px;
            font-weight: 600;
            border-radius: 8px;
        }
        QPushButton:hover {
            background: #dc2626;
        }
    )");
    connect(confirmBtn, &QPushButton::clicked, this, &QDialog::accept);

    btnLayout->addWidget(cancelBtn);
    btnLayout->addWidget(confirmBtn);
    cardLayout->addLayout(btnLayout);

    outerLayout->addWidget(card);
}

bool ConfirmDialog::confirm(QWidget* parent, const QString& title, const QString& message,
                           const QString& confirmText) {
    ConfirmDialog dlg(title, message, confirmText, parent);
    return dlg.exec() == QDialog::Accepted;
}
