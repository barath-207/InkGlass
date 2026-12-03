#include "drawingcanvas.h"
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QTabletEvent>

DrawingCanvas::DrawingCanvas(QWidget *parent) : QWidget(parent) {
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_NoSystemBackground);
    setMouseTracking(true);
    setTabletTracking(true);
    setFocusPolicy(Qt::StrongFocus);
}
void DrawingCanvas::setPen(const QColor &color) { penColor_ = color; eraser_ = false; }
void DrawingCanvas::setWidth(qreal width) { penWidth_ = qBound(1.0, width, 24.0); }
void DrawingCanvas::setEraser(bool enabled) { eraser_ = enabled; }
void DrawingCanvas::undo() { if (!strokes_.isEmpty()) { strokes_.removeLast(); update(); } }
void DrawingCanvas::clear() { strokes_.clear(); current_ = Stroke{}; update(); }
void DrawingCanvas::appendPoint(const QPointF &point) {
    if (!drawing_) return;
    if (current_.points.isEmpty() || QLineF(current_.points.constLast(), point).length() > 0.4)
        current_.points.append(point);
    update();
}
void DrawingCanvas::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    auto draw = [&painter](const Stroke &stroke) {
        if (stroke.points.isEmpty()) return;
        QPen pen(stroke.color, stroke.width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter.setPen(pen);
        if (stroke.points.size() == 1) painter.drawPoint(stroke.points.first());
        else {
            QPainterPath path(stroke.points.first());
            for (int i = 1; i < stroke.points.size(); ++i) path.lineTo(stroke.points.at(i));
            painter.drawPath(path);
        }
    };
    for (const auto &stroke : strokes_) draw(stroke);
    if (drawing_) draw(current_);
}
void DrawingCanvas::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    drawing_ = true;
    current_ = Stroke{{event->position()}, eraser_ ? QColor(Qt::transparent) : penColor_, penWidth_};
    if (eraser_) { drawing_ = false; return; }
    update();
}
void DrawingCanvas::mouseMoveEvent(QMouseEvent *event) {
    if (drawing_ && (event->buttons() & Qt::LeftButton)) appendPoint(event->position());
}
void DrawingCanvas::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton || !drawing_) return;
    appendPoint(event->position());
    if (!current_.points.isEmpty()) strokes_.append(current_);
    current_ = Stroke{};
    drawing_ = false;
    update();
}
void DrawingCanvas::tabletEvent(QTabletEvent *event) {
    const QPointF point = event->position();
    if (event->type() == QEvent::TabletPress) {
        drawing_ = true;
        current_ = Stroke{{point}, penColor_, qMax(1.0, penWidth_ * qMax(0.15, event->pressure()))};
    } else if (event->type() == QEvent::TabletMove && drawing_) {
        current_.width = qMax(1.0, penWidth_ * qMax(0.15, event->pressure()));
        appendPoint(point);
    } else if (event->type() == QEvent::TabletRelease && drawing_) {
        appendPoint(point);
        if (!current_.points.isEmpty()) strokes_.append(current_);
        current_ = Stroke{};
        drawing_ = false;
        update();
    }
    event->accept();
}
