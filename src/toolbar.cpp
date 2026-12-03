#include "toolbar.h"
#include "drawingcanvas.h"
#include "overlaywindow.h"
#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QSlider>
#include <QIcon>
#include <QPixmap>

static QPushButton *toolButton(const QString &t,const QString &tip){
 auto *b=new QPushButton(t);b->setToolTip(tip);b->setFixedSize(30,30);b->setFocusPolicy(Qt::NoFocus);return b;
}
static QIcon eraserIcon(){
 QPixmap pm(24,24);pm.fill(Qt::transparent);QPainter p(&pm);p.setRenderHint(QPainter::Antialiasing);
 p.translate(12,12);p.rotate(-42);p.setPen(QPen(QColor("#F1F5F9"),1.3));
 p.setBrush(QColor("#E2E8F0"));p.drawRoundedRect(QRectF(-5.5,-9,11,15),2,2);
 p.setBrush(QColor("#94A3B8"));p.drawRect(QRectF(-5.5,1,11,5));p.setPen(QPen(QColor("#64748B"),1));p.drawLine(-5,1,5,1);
 return QIcon(pm);
}
static QIcon clearIcon(){
 QPixmap pm(24,24);pm.fill(Qt::transparent);QPainter p(&pm);p.setRenderHint(QPainter::Antialiasing);
 p.setPen(QPen(QColor("#E2E8F0"),1.7,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
 p.drawLine(5,7,19,7);p.drawLine(9,4,15,4);p.drawRoundedRect(QRectF(7,8,10,12),1.5,1.5);
 p.drawLine(10,10,10,17);p.drawLine(14,10,14,17);return QIcon(pm);
}
Toolbar::Toolbar(DrawingCanvas *canvas,OverlayWindow *overlay):QFrame(nullptr,Qt::Tool|Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint){
 setObjectName("InkGlassToolbar");
 setStyleSheet("#InkGlassToolbar{background:rgba(25,28,35,235);border:1px solid rgba(255,255,255,35);border-radius:12px;color:white;}QPushButton{background:rgba(255,255,255,12);border:0;border-radius:7px;color:white;font-weight:600;}QPushButton:hover{background:rgba(255,255,255,35);}QPushButton:checked{background:rgba(59,130,246,100);}QSlider::groove:horizontal{height:4px;background:#555;border-radius:2px;}QSlider::handle:horizontal{background:white;width:12px;margin:-5px 0;border-radius:6px;}");
 auto *layout=new QHBoxLayout(this);layout->setContentsMargins(9,7,9,7);layout->setSpacing(5);
 dragHandle_=new QLabel("⠿ InkGlass",this);dragHandle_->setToolTip("Drag to move toolbar");dragHandle_->setCursor(Qt::SizeAllCursor);dragHandle_->setStyleSheet("color:#D7DCE5;padding:0 5px;");dragHandle_->installEventFilter(this);layout->addWidget(dragHandle_);
 const QList<QPair<QString,QColor>> pens{{"●",QColor("#EF4444")},{"●",QColor("#2563EB")},{"●",QColor("#16A34A")},{"●",QColor("#FACC15")}};
 for(const auto &pen:pens){auto *b=toolButton(pen.first,pen.second.name());b->setStyleSheet(QString("color:%1;font-size:20px;").arg(pen.second.name()));connect(b,&QPushButton::clicked,this,[canvas,color=pen.second]{canvas->setPen(color);});layout->addWidget(b);}
 auto *eraser=toolButton("", "Eraser (E)");eraser->setIcon(eraserIcon());eraser->setIconSize(QSize(21,21));connect(eraser,&QPushButton::clicked,this,[canvas]{canvas->setEraser(true);});layout->addWidget(eraser);
 auto *slider=new QSlider(Qt::Horizontal,this);slider->setRange(1,24);slider->setValue(qRound(canvas->penWidth()));slider->setFixedWidth(65);slider->setFocusPolicy(Qt::NoFocus);connect(slider,&QSlider::valueChanged,canvas,&DrawingCanvas::setWidth);layout->addWidget(slider);
 auto *undo=toolButton("↶","Undo last stroke (Ctrl+Z)");connect(undo,&QPushButton::clicked,canvas,&DrawingCanvas::undo);layout->addWidget(undo);
 auto *clear=toolButton("","Clear all annotations (C)");clear->setIcon(clearIcon());clear->setIconSize(QSize(20,20));connect(clear,&QPushButton::clicked,canvas,&DrawingCanvas::clear);layout->addWidget(clear);

 interactionButton_=toolButton("🖱","Interact with apps behind InkGlass");interactionButton_->setCheckable(true);
 connect(interactionButton_,&QPushButton::clicked,overlay,&OverlayWindow::togglePassThrough);
 layout->addWidget(interactionButton_);

 auto *hide=toolButton("–","Hide toolbar (T to show)");connect(hide,&QPushButton::clicked,this,&QWidget::hide);layout->addWidget(hide);
 auto *close=toolButton("⏻","Deactivate InkGlass (Esc)");connect(close,&QPushButton::clicked,overlay,&OverlayWindow::toggle);layout->addWidget(close);
 adjustSize();
}
void Toolbar::setPassThroughIndicator(bool enabled){
 if(!interactionButton_)return;
 interactionButton_->blockSignals(true);
 interactionButton_->setChecked(enabled);
 interactionButton_->setText(enabled?"✋":"🖱");
 interactionButton_->setToolTip(enabled?"Screen interaction ON: click and use apps behind the overlay. Click to return to drawing.":"Screen interaction OFF: draw on the overlay. Click to interact with apps behind.");
 interactionButton_->blockSignals(false);
}
bool Toolbar::eventFilter(QObject *watched,QEvent *event){
 if(watched==dragHandle_){
  if(event->type()==QEvent::MouseButtonPress){auto *m=static_cast<QMouseEvent*>(event);if(m->button()==Qt::LeftButton){dragging_=true;dragOffset_=m->globalPosition().toPoint()-frameGeometry().topLeft();return true;}}
  else if(event->type()==QEvent::MouseMove&&dragging_){auto *m=static_cast<QMouseEvent*>(event);if(m->buttons()&Qt::LeftButton){move(m->globalPosition().toPoint()-dragOffset_);return true;}}
  else if(event->type()==QEvent::MouseButtonRelease){dragging_=false;return true;}
 }
 return QFrame::eventFilter(watched,event);
}