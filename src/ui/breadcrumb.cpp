#include "breadcrumb.h"
#include <QLabel>

Breadcrumb::Breadcrumb(QWidget* parent)
    : QWidget(parent)
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(4);
    m_layout->addStretch();
}

void Breadcrumb::clear() {
    QLayoutItem* item;
    while ((item = m_layout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
}

void Breadcrumb::setPath(const QVector<QPair<QString, QString>>& path) {
    clear();

    for (int i = 0; i < path.size(); i++) {
        auto [id, name] = path[i];

        auto* btn = new QPushButton(i == 0 ? "🏠" : name, this);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setFlat(true);

        bool isLast = (i == path.size() - 1);
        QString color = isLast ? "#3b82f6" : "#94a3b8";
        QString weight = isLast ? "700" : "600";

        btn->setStyleSheet(QString(R"(
            QPushButton {
                color: %1;
                font-size: 14px;
                font-weight: %2;
                border: none;
                padding: 4px 8px;
                border-radius: 6px;
                background: transparent;
            }
            QPushButton:hover {
                background: rgba(59, 130, 246, 0.1);
                color: #60a5fa;
            }
        )").arg(color, weight));

        connect(btn, &QPushButton::clicked, this, [this, id]() {
            emit navigated(id);
        });

        m_layout->addWidget(btn);

        // Add chevron separator (except after last item)
        if (!isLast) {
            auto* chevron = new QLabel("›", this);
            chevron->setStyleSheet("color: #64748b; font-size: 18px; font-weight: bold;");
            m_layout->addWidget(chevron);
        }
    }

    m_layout->addStretch();
}
