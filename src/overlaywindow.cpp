#include "overlaywindow.h"
#include "drawingcanvas.h"
#include "toolbar.h"

#include <QColor>
#include <QGuiApplication>
#include <QKeySequence>
#include <QScreen>
#include <QShortcut>
#include <QWindow>

#include <functional>
#include <utility>

OverlayWindow::OverlayWindow(QWidget *parent)
    : QWidget(parent, Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint) {
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_NoSystemBackground);
    setWindowTitle(QStringLiteral("InkGlass"));

    canvas_ = new DrawingCanvas(this);
    // Keep the toolbar as its own native window so it remains clickable while
    // the fullscreen drawing surface passes all input to the desktop below.
    toolbar_ = new Toolbar(canvas_, nullptr);

    auto bind = [this](const QKeySequence &sequence, std::function<void()> callback) {
        auto *shortcut = new QShortcut(sequence, this);
        shortcut->setContext(Qt::ApplicationShortcut);
        connect(shortcut, &QShortcut::activated, this, std::move(callback));
    };

    bind(QKeySequence(Qt::Key_1), [this] { canvas_->setPen(QColor("#EF4444")); });
    bind(QKeySequence(Qt::Key_2), [this] { canvas_->setPen(QColor("#2563EB")); });
    bind(QKeySequence(Qt::Key_3), [this] { canvas_->setPen(QColor("#16A34A")); });
    bind(QKeySequence(Qt::Key_4), [this] { canvas_->setPen(QColor("#FACC15")); });
    bind(QKeySequence(Qt::Key_E), [this] { canvas_->setEraser(true); });
    bind(QKeySequence(Qt::CTRL | Qt::Key_Z), [this] { canvas_->undo(); });
    bind(QKeySequence(Qt::Key_C), [this] { canvas_->clear(); });
    bind(QKeySequence(Qt::Key_T), [this] {
        toolbar_->setVisible(!toolbar_->isVisible());
        if (toolbar_->isVisible()) toolbar_->raise();
    });
    bind(QKeySequence(Qt::Key_Escape), [this] { deactivate(); });
}

void OverlayWindow::showOverlay() { activate(); }

void OverlayWindow::activate() {
    if (active_) return;
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) return;

    setGeometry(screen->geometry());
    canvas_->setGeometry(rect());
    // Do not clear here: drawings remain while switching modes and when
    // the activation shortcut is used again during the same session.
    showFullScreen();
    raise();
    if (!passThrough_) {
        activateWindow();
        setFocus(Qt::OtherFocusReason);
    }

    toolbar_->adjustSize();
    const QRect area = screen->geometry();
    if (!toolbarPositioned_) {
        toolbar_->move(area.x() + (area.width() - toolbar_->width()) / 2, area.y() + 18);
        toolbarPositioned_ = true;
    }
    toolbar_->show();
    toolbar_->raise();
    active_ = true;
    setPassThrough(passThrough_);
}

void OverlayWindow::deactivate() {
    if (!active_) return;
    toolbar_->hide();
    hide();
    active_ = false;
}

void OverlayWindow::toggle() {
    active_ ? deactivate() : activate();
}

void OverlayWindow::togglePassThrough() {
    if (!active_) return;
    setPassThrough(!passThrough_);
}

void OverlayWindow::setPassThrough(bool enabled) {
    if (passThrough_ == enabled && isVisible()) return;
    passThrough_ = enabled;
    if (!active_) return;

    // Qt maps this flag to a transparent input region on supported platforms
    // (including KDE's Qt Wayland backend). The overlay stays visible/topmost,
    // but pointer and tablet events reach the window underneath.
    Qt::WindowFlags flags = windowFlags();
    if (enabled)
        flags |= Qt::WindowTransparentForInput;
    else
        flags &= ~Qt::WindowTransparentForInput;

    setWindowFlags(flags);
    showFullScreen();
    raise();
    // The toolbar is an independent top-level tool window. Keep it outside
    // the click-through overlay so it remains visible and interactive.
    toolbar_->setPassThroughIndicator(passThrough_);
    toolbar_->show();
    toolbar_->raise();
    if (!passThrough_) {
        activateWindow();
        setFocus(Qt::OtherFocusReason);
    }
}

void OverlayWindow::keyPressEvent(QKeyEvent *event) {
    QWidget::keyPressEvent(event);
}