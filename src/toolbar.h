#pragma once
#include <QFrame>
class DrawingCanvas;
class OverlayWindow;
class Toolbar final : public QFrame {
    Q_OBJECT
public:
    Toolbar(DrawingCanvas *canvas, OverlayWindow *overlay);
private:
    QPoint dragOffset_;
    bool dragging_ = false;
protected:
    void mousePressEvent(QMouseEvent *) override;
    void mouseMoveEvent(QMouseEvent *) override;
    void mouseReleaseEvent(QMouseEvent *) override;
};
