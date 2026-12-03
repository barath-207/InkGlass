#pragma once
#include <QColor>
#include <QPointF>
#include <QPixmap>
#include <QVector>
#include <QWidget>
#include <QPainter>
struct StrokePoint { QPointF position; qreal pressure = 1.0; };
struct Stroke { QVector<StrokePoint> points; QColor color; qreal baseWidth = 3.0; };
class DrawingCanvas final : public QWidget {
 Q_OBJECT
public:
 explicit DrawingCanvas(QWidget *parent=nullptr);
 void setPen(const QColor &color);
 void setWidth(qreal width);
 qreal penWidth() const { return penWidth_; }
 void setEraser(bool enabled);
 void undo(); void clear();
protected:
 void paintEvent(QPaintEvent *) override;
 void resizeEvent(QResizeEvent *) override;
 void mousePressEvent(QMouseEvent *) override;
 void mouseMoveEvent(QMouseEvent *) override;
 void mouseReleaseEvent(QMouseEvent *) override;
 void tabletEvent(QTabletEvent *) override;
private:
 QVector<Stroke> strokes_; Stroke current_; QPixmap finishedLayer_;
 QColor penColor_{QStringLiteral("#EF4444")};
 qreal penWidth_=3.0; bool drawing_=false; bool eraser_=false;
 void appendPoint(const QPointF &, qreal);
 void eraseAt(const QPointF &);
 void rebuildFinishedLayer();
 void drawStroke(QPainter &, const Stroke &) const;
};