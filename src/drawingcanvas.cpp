#include "drawingcanvas.h"

#include <QLineF>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>
#include <QTabletEvent>

DrawingCanvas::DrawingCanvas(QWidget *parent) : QWidget(parent) {
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_NoSystemBackground);
    setMouseTracking(true);
    setTabletTracking(true);
    setFocusPolicy(Qt::StrongFocus);
}

void DrawingCanvas::setPen(const QColor &color) {
    penColor_ = color;
    eraser_ = false;
}

void DrawingCanvas::setWidth(qreal width) {
    penWidth_ = qBound(1.0, width, 24.0);
}

void DrawingCanvas::setEraser(bool enabled) {
    eraser_ = enabled;
}

void DrawingCanvas::undo() {
    if (!strokes_.isEmpty()) {
        strokes_.removeLast();
        update();
    }
}

void DrawingCanvas::clear() {
    strokes_.clear();
    current_ = Stroke{};
    drawing_ = false;
    update();
}

void DrawingCanvas::appendPoint(const QPointF &point) {
    if (!drawing_)
        return;

    if (current_.points.isEmpty() ||
        QLineF(current_.points.constLast(), point).length() > 0.4) {
        current_.points.append(point);
    }
    update();
}

void DrawingCanvas::eraseAt(const QPointF &point) {
    const qreal radius = qMax<qreal>(10.0, penWidth_ * 1.5);

    for (qsizetype i = strokes_.size() - 1; i >= 0; --i) {
        const Stroke &stroke = strokes_.at(i);
        if (stroke.points.isEmpty())
            continue;

        bool hit = false;
        if (stroke.points.size() == 1) {
            hit = QLineF(stroke.points.first(), point).length() <=
                  radius + stroke.width / 2.0;
        } else {
            QPainterPath path(stroke.points.first());
            for (qsizetype j = 1; j < stroke.points.size(); ++j)
                path.lineTo(stroke.points.at(j));

            QPainterPathStroker stroker;
            stroker.setWidth(radius * 2.0 + stroke.width);
            stroker.setCapStyle(Qt::RoundCap);
            stroker.setJoinStyle(Qt::RoundJoin);
            hit = stroker.createStroke(path).contains(point);
        }

        if (hit)
            strokes_.removeAt(i);
    }
    update();
}

void DrawingCanvas::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const auto drawStroke = [&painter](const Stroke &stroke) {
        if (stroke.points.isEmpty())
            return;

        QPen pen(stroke.color, stroke.width, Qt::SolidLine,
                 Qt::RoundCap, Qt::RoundJoin);
        painter.setPen(pen);

        if (stroke.points.size() == 1) {
            painter.drawPoint(stroke.points.first());
            return;
        }

        QPainterPath path(stroke.points.first());
        for (qsizetype i = 1; i < stroke.points.size(); ++i)
            path.lineTo(stroke.points.at(i));
        painter.drawPath(path);
    };

    for (const Stroke &stroke : strokes_)
        drawStroke(stroke);

    if (drawing_ && !eraser_)
        drawStroke(current_);
}

void DrawingCanvas::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton)
        return;

    drawing_ = true;
    if (eraser_) {
        eraseAt(event->position());
        return;
    }

    current_ = Stroke{{event->position()}, penColor_, penWidth_};
    update();
}

void DrawingCanvas::mouseMoveEvent(QMouseEvent *event) {
    if (!drawing_ || !(event->buttons() & Qt::LeftButton))
        return;

    if (eraser_)
        eraseAt(event->position());
    else
        appendPoint(event->position());
}

void DrawingCanvas::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton || !drawing_)
        return;

    if (!eraser_) {
        appendPoint(event->position());
        if (!current_.points.isEmpty())
            strokes_.append(current_);
    }

    current_ = Stroke{};
    drawing_ = false;
    update();
}

void DrawingCanvas::tabletEvent(QTabletEvent *event) {
    const QPointF point = event->position();

    if (event->type() == QEvent::TabletPress) {
        drawing_ = true;
        if (eraser_) {
            eraseAt(point);
        } else {
            const qreal pressure = qMax<qreal>(0.15, event->pressure());
            current_ = Stroke{{point}, penColor_, penWidth_ * pressure};
        }
    } else if (event->type() == QEvent::TabletMove && drawing_) {
        if (eraser_) {
            eraseAt(point);
        } else {
            current_.width = penWidth_ * qMax<qreal>(0.15, event->pressure());
            appendPoint(point);
        }
    } else if (event->type() == QEvent::TabletRelease && drawing_) {
        if (!eraser_) {
            appendPoint(point);
            if (!current_.points.isEmpty())
                strokes_.append(current_);
        }
        current_ = Stroke{};
        drawing_ = false;
        update();
    }

    event->accept();
}
