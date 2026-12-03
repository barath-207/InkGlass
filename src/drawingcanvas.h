#pragma once
#include <QColor>
#include <QPointF>
#include <QVector>
#include <QWidget>

struct Stroke {
    QVector<QPointF> points;
    QColor color;
    qreal width = 3.0;
};

class DrawingCanvas final : public QWidget {
    Q_OBJECT
public:
    explicit DrawingCanvas(QWidget *parent = nullptr);
    void setPen(const QColor &color);
    void setWidth(qreal width);
    void setEraser(bool enabled);
    void undo();
    void clear();

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
    void mouseMoveEvent(QMouseEvent *) override;
    void mouseReleaseEvent(QMouseEvent *) override;
    void tabletEvent(QTabletEvent *) override;

private:
    QVector<Stroke> strokes_;
    Stroke current_;
    QColor penColor_{QStringLiteral("#EF4444")};
    qreal penWidth_ = 3.0;
    bool drawing_ = false;
    bool eraser_ = false;

    void appendPoint(const QPointF &point);
    void eraseAt(const QPointF &point);
};
