#include "toolbar.h"
#include "drawingcanvas.h"
#include "overlaywindow.h"
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QPushButton>
#include <QSlider>
#include <QLabel>

static QPushButton *toolButton(const QString &text, const QString &tip) {
    auto *button = new QPushButton(text);
    button->setToolTip(tip);
    button->setFixedSize(30, 30);
    return button;
}
Toolbar::Toolbar(DrawingCanvas *canvas, OverlayWindow *overlay) {
    setObjectName("InkGlassToolbar");
    setStyleSheet("#InkGlassToolbar{background:rgba(25,28,35,235);border:1px solid rgba(255,255,255,35);border-radius:12px;color:white;} QPushButton{background:rgba(255,255,255,12);border:0;border-radius:7px;color:white;font-weight:600;} QPushButton:hover{background:rgba(255,255,255,35);} QSlider::groove:horizontal{height:4px;background:#555;border-radius:2px;} QSlider::handle:horizontal{background:white;width:12px;margin:-5px 0;border-radius:6px;}");
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(9, 7, 9, 7);
    layout->setSpacing(5);
    const QList<QPair<QString,QColor>> pens{{"●", QColor("#EF4444")},{"●", QColor("#2563EB")},{"●", QColor("#16A34A")},{"●", QColor("#FACC15")}};
    for (const auto &pen : pens) {
        auto *button = toolButton(pen.first, pen.second.name());
        button->setStyleSheet(QString("color:%1;font-size:20px;").arg(pen.second.name()));
        connect(button, &QPushButton::clicked, this, [canvas, color=pen.second]{ canvas->setPen(color); });
        layout->addWidget(button);
    }
    auto *eraser = toolButton("⌫", "Eraser (E)");
    connect(eraser, &QPushButton::clicked, this, [canvas]{ canvas->setEraser(true); });
    layout->addWidget(eraser);
    auto *slider = new QSlider(Qt::Horizontal);
    slider->setRange(1, 24); slider->setValue(3); slider->setFixedWidth(65);
    connect(slider, &QSlider::valueChanged, canvas, &DrawingCanvas::setWidth);
    layout->addWidget(slider);
    auto *undo = toolButton("↶", "Undo (Ctrl+Z)");
    connect(undo, &QPushButton::clicked, canvas, &DrawingCanvas::undo);
    layout->addWidget(undo);
    auto *clear = toolButton("×", "Clear all (C)");
    connect(clear, &QPushButton::clicked, canvas, &DrawingCanvas::clear);
    layout->addWidget(clear);
    auto *hide = toolButton("–", "Hide toolbar");
    connect(hide, &QPushButton::clicked, this, &QWidget::hide);
    layout->addWidget(hide);
    auto *close = toolButton("⏻", "Deactivate (Esc)");
    connect(close, &QPushButton::clicked, overlay, &OverlayWindow::toggle);
    layout->addWidget(close);
    adjustSize();
}
void Toolbar::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) { dragging_ = true; dragOffset_ = event->globalPosition().toPoint() - frameGeometry().topLeft(); }
}
void Toolbar::mouseMoveEvent(QMouseEvent *event) {
    if (dragging_ && (event->buttons() & Qt::LeftButton)) move(event->globalPosition().toPoint() - dragOffset_);
}
void Toolbar::mouseReleaseEvent(QMouseEvent *event) { Q_UNUSED(event); dragging_ = false; }
