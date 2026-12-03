#include "toolbar.h"
#include "drawingcanvas.h"
#include "overlaywindow.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPushButton>
#include <QSlider>

static QPushButton *toolButton(const QString &text, const QString &tip) {
    auto *button = new QPushButton(text);
    button->setToolTip(tip);
    button->setFixedSize(30, 30);
    button->setFocusPolicy(Qt::NoFocus);
    return button;
}

Toolbar::Toolbar(DrawingCanvas *canvas, OverlayWindow *overlay)
    : QFrame(overlay) {
    setObjectName(QStringLiteral("InkGlassToolbar"));
    setStyleSheet(QStringLiteral(
        "#InkGlassToolbar{background:rgba(25,28,35,235);"
        "border:1px solid rgba(255,255,255,35);border-radius:12px;color:white;}"
        "QPushButton{background:rgba(255,255,255,12);border:0;"
        "border-radius:7px;color:white;font-weight:600;}"
        "QPushButton:hover{background:rgba(255,255,255,35);}"
        "QSlider::groove:horizontal{height:4px;background:#555;border-radius:2px;}"
        "QSlider::handle:horizontal{background:white;width:12px;"
        "margin:-5px 0;border-radius:6px;}"));

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(9, 7, 9, 7);
    layout->setSpacing(5);

    dragHandle_ = new QLabel(QStringLiteral("⠿ InkGlass"), this);
    dragHandle_->setToolTip(QStringLiteral("Drag to move toolbar"));
    dragHandle_->setCursor(Qt::SizeAllCursor);
    dragHandle_->setStyleSheet(QStringLiteral("color:#D7DCE5;padding:0 5px;"));
    dragHandle_->installEventFilter(this);
    layout->addWidget(dragHandle_);

    const QList<QPair<QString, QColor>> pens{
        {QStringLiteral("●"), QColor("#EF4444")},
        {QStringLiteral("●"), QColor("#2563EB")},
        {QStringLiteral("●"), QColor("#16A34A")},
        {QStringLiteral("●"), QColor("#FACC15")}
    };

    for (const auto &pen : pens) {
        auto *button = toolButton(pen.first, pen.second.name());
        button->setStyleSheet(QStringLiteral("color:%1;font-size:20px;")
                                  .arg(pen.second.name()));
        connect(button, &QPushButton::clicked, this,
                [canvas, color = pen.second] { canvas->setPen(color); });
        layout->addWidget(button);
    }

    auto *eraser = toolButton(QStringLiteral("⌫"), QStringLiteral("Eraser (E)"));
    connect(eraser, &QPushButton::clicked, this,
            [canvas] { canvas->setEraser(true); });
    layout->addWidget(eraser);

    auto *slider = new QSlider(Qt::Horizontal, this);
    slider->setRange(1, 24);
    slider->setValue(3);
    slider->setFixedWidth(65);
    slider->setFocusPolicy(Qt::NoFocus);
    connect(slider, &QSlider::valueChanged, canvas, &DrawingCanvas::setWidth);
    layout->addWidget(slider);

    auto *undo = toolButton(QStringLiteral("↶"), QStringLiteral("Undo (Ctrl+Z)"));
    connect(undo, &QPushButton::clicked, canvas, &DrawingCanvas::undo);
    layout->addWidget(undo);

    auto *clear = toolButton(QStringLiteral("×"), QStringLiteral("Clear all (C)"));
    connect(clear, &QPushButton::clicked, canvas, &DrawingCanvas::clear);
    layout->addWidget(clear);

    auto *hide = toolButton(QStringLiteral("–"), QStringLiteral("Hide toolbar (T to show)"));
    connect(hide, &QPushButton::clicked, this, &QWidget::hide);
    layout->addWidget(hide);

    auto *close = toolButton(QStringLiteral("⏻"), QStringLiteral("Deactivate (Esc)"));
    connect(close, &QPushButton::clicked, overlay, &OverlayWindow::toggle);
    layout->addWidget(close);

    adjustSize();
}

bool Toolbar::eventFilter(QObject *watched, QEvent *event) {
    if (watched == dragHandle_) {
        if (event->type() == QEvent::MouseButtonPress) {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->button() == Qt::LeftButton) {
                dragging_ = true;
                dragOffset_ = mouse->globalPosition().toPoint() - frameGeometry().topLeft();
                return true;
            }
        } else if (event->type() == QEvent::MouseMove && dragging_) {
            auto *mouse = static_cast<QMouseEvent *>(event);
            if (mouse->buttons() & Qt::LeftButton) {
                move(mouse->globalPosition().toPoint() - dragOffset_);
                return true;
            }
        } else if (event->type() == QEvent::MouseButtonRelease) {
            dragging_ = false;
            return true;
        }
    }
    return QFrame::eventFilter(watched, event);
}
