#pragma once
#include <QFrame>
class DrawingCanvas;
class OverlayWindow;
class QLabel;
class QPushButton;
class Toolbar final : public QFrame {
    Q_OBJECT
public:
    Toolbar(DrawingCanvas *canvas, OverlayWindow *overlay);
    void setPassThroughIndicator(bool enabled);
protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
private:
    QLabel *dragHandle_ = nullptr;
    QPushButton *interactionButton_ = nullptr;
    QPoint dragOffset_;
    bool dragging_ = false;
};