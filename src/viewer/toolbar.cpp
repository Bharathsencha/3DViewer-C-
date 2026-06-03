#include "toolbar.h"
#include <QLabel>

ViewerToolbar::ViewerToolbar(QWidget* parent)
    : QWidget(parent)
{
    setFixedHeight(48);
    setObjectName("viewerToolbar");

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(12, 4, 12, 4);
    layout->setSpacing(4);

    // View preset buttons
    auto* btnFit = createButton("⊞", "Fit to View");
    connect(btnFit, &QToolButton::clicked, this, &ViewerToolbar::fitToView);

    layout->addWidget(btnFit);
    layout->addWidget(createSeparator());

    auto* btnFront = createButton("F", "Front View");
    auto* btnBack = createButton("Bk", "Back View");
    auto* btnLeft = createButton("L", "Left View");
    auto* btnRight = createButton("R", "Right View");
    auto* btnTop = createButton("T", "Top View");
    auto* btnBottom = createButton("Bt", "Bottom View");

    connect(btnFront, &QToolButton::clicked, this, &ViewerToolbar::frontView);
    connect(btnBack, &QToolButton::clicked, this, &ViewerToolbar::backView);
    connect(btnLeft, &QToolButton::clicked, this, &ViewerToolbar::leftView);
    connect(btnRight, &QToolButton::clicked, this, &ViewerToolbar::rightView);
    connect(btnTop, &QToolButton::clicked, this, &ViewerToolbar::topView);
    connect(btnBottom, &QToolButton::clicked, this, &ViewerToolbar::bottomView);

    layout->addWidget(btnFront);
    layout->addWidget(btnBack);
    layout->addWidget(btnLeft);
    layout->addWidget(btnRight);
    layout->addWidget(btnTop);
    layout->addWidget(btnBottom);

    layout->addWidget(createSeparator());

    // Toggle buttons
    auto* btnWireframe = createToggleButton("◫", "Toggle Wireframe");
    auto* btnGrid = createToggleButton("▦", "Toggle Grid");
    btnGrid->setChecked(true);

    connect(btnWireframe, &QToolButton::toggled, this, &ViewerToolbar::wireframeToggled);
    connect(btnGrid, &QToolButton::toggled, this, &ViewerToolbar::gridToggled);

    layout->addWidget(btnWireframe);
    layout->addWidget(btnGrid);

    layout->addStretch();

    // Hints
    auto* hint = new QLabel("LMB: Orbit  |  Shift+LMB / MMB: Pan  |  Scroll: Zoom", this);
    hint->setObjectName("toolbarHint");
    hint->setStyleSheet("color: #64748b; font-size: 11px;");
    layout->addWidget(hint);

    setDarkMode(true);
}

void ViewerToolbar::setDarkMode(bool isDark) {
    const QString bg = isDark ? "#1e293b" : "#f8fafc";
    const QString buttonBg = isDark ? "#26364d" : "#ffffff";
    const QString buttonHover = isDark ? "#334155" : "#eef2f7";
    const QString border = isDark ? "#40516a" : "#dbe3ee";
    const QString text = isDark ? "#f8fafc" : "#111827";
    const QString muted = isDark ? "#94a3b8" : "#64748b";

    setStyleSheet(QString("#viewerToolbar { background: %1; border-bottom: 1px solid %2; }")
        .arg(bg, border));

    const QString buttonStyle = QString(R"(
        QToolButton {
            background: %1;
            color: %2;
            border: 1px solid %3;
            border-radius: 8px;
            font-size: 13px;
            font-weight: 700;
        }
        QToolButton:hover {
            background: %4;
            border-color: #3b82f6;
        }
        QToolButton:pressed, QToolButton:checked {
            background: #3b82f6;
            border-color: #3b82f6;
            color: #ffffff;
        }
    )").arg(buttonBg, text, border, buttonHover);

    for (auto* button : findChildren<QToolButton*>()) {
        button->setStyleSheet(buttonStyle);
    }
    for (auto* sep : findChildren<QWidget*>("toolbarSeparator")) {
        sep->setStyleSheet(QString("background: %1;").arg(border));
    }
    if (auto* hint = findChild<QLabel*>("toolbarHint")) {
        hint->setStyleSheet(QString("color: %1; font-size: 11px;").arg(muted));
    }
}

QToolButton* ViewerToolbar::createButton(const QString& text, const QString& tooltip) {
    auto* btn = new QToolButton(this);
    btn->setText(text);
    btn->setToolTip(tooltip);
    btn->setFixedSize(36, 36);
    btn->setObjectName("toolbarButton");
    return btn;
}

QToolButton* ViewerToolbar::createToggleButton(const QString& text, const QString& tooltip) {
    auto* btn = new QToolButton(this);
    btn->setText(text);
    btn->setToolTip(tooltip);
    btn->setFixedSize(36, 36);
    btn->setCheckable(true);
    btn->setObjectName("toolbarToggle");
    return btn;
}

QWidget* ViewerToolbar::createSeparator() {
    auto* sep = new QWidget(this);
    sep->setObjectName("toolbarSeparator");
    sep->setFixedSize(1, 28);
    sep->setStyleSheet("background: #4a5568;");
    return sep;
}
