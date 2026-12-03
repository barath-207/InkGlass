#include "overlaywindow.h"
#include "drawingcanvas.h"
#include "toolbar.h"

#include <QColor>
#include <QGuiApplication>
#include <QKeySequence>
#include <QScreen>
#include <QShortcut>

#include <functional>
#include <utility>

OverlayWindow::OverlayWindow(QWidget *parent)
    : QWidget(parent, Qt::Tool | Qt::FramelessWindowHint |
                       Qt::WindowStaysOnTopHint) {
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_NoSystemBackground);
    setWindowTitle(QStringLiteral("InkGlass"));

    canvas_ = new DrawingCanvas(this);
    toolbar_ = new Toolbar(canvas_, this);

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
        if (toolbar_->isVisible())
            toolbar_->raise();
    });
    bind(QKeySequence(Qt::Key_Escape), [this] { deactivate(); });
}

void OverlayWindow::showOverlay() {
    activate();
}

void OverlayWindow::activate() {
    if (active_)
        return;

    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen)
        return;

    setGeometry(screen->geometry());
    canvas_->setGeometry(rect());
    canvas_->clear();

    showFullScreen();
    raise();
    activateWindow();
    setFocus(Qt::OtherFocusReason);

    toolbar_->adjustSize();
    toolbar_->move((width() - toolbar_->width()) / 2, 18);
    toolbar_->show();
    toolbar_->raise();

    active_ = true;
}

void OverlayWindow::deactivate() {
    if (!active_)
        return;

    canvas_->clear();
    toolbar_->hide();
    hide();
    active_ = false;
}

void OverlayWindow::toggle() {
    active_ ? deactivate() : activate();
}

void OverlayWindow::keyPressEvent(QKeyEvent *event) {
    QWidget::keyPressEvent(event);
}
