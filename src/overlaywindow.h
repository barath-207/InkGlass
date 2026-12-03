#pragma once
#include <QWidget>
class DrawingCanvas;
class Toolbar;
class OverlayWindow final : public QWidget {
    Q_OBJECT
public:
    explicit OverlayWindow(QWidget *parent = nullptr);
    void showOverlay();
public slots:
    void toggle();
    void togglePassThrough();
    void setPassThrough(bool enabled);
protected:
    void keyPressEvent(QKeyEvent *) override;
private:
    DrawingCanvas *canvas_;
    Toolbar *toolbar_;
    bool active_ = false;
    bool passThrough_ = false;
    bool toolbarPositioned_ = false;
    void activate();
    void deactivate();
};