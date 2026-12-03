#include "drawingcanvas.h"
#include <QLineF>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>
#include <QSettings>
#include <QTabletEvent>
#include <cmath>

DrawingCanvas::DrawingCanvas(QWidget *parent):QWidget(parent) {
 setAttribute(Qt::WA_TranslucentBackground); setAttribute(Qt::WA_NoSystemBackground);
 setMouseTracking(false); setTabletTracking(true); setFocusPolicy(Qt::StrongFocus);
 QSettings s; penWidth_=qBound(1.0,s.value("penWidth",3.0).toReal(),24.0);
 finishedLayer_=QPixmap(size()); finishedLayer_.fill(Qt::transparent);
}
void DrawingCanvas::setPen(const QColor &c){penColor_=c;eraser_=false;}
void DrawingCanvas::setWidth(qreal w){penWidth_=qBound(1.0,w,24.0);QSettings s;s.setValue("penWidth",penWidth_);}
void DrawingCanvas::setEraser(bool e){eraser_=e;}

void DrawingCanvas::drawStroke(QPainter &p,const Stroke &s) const {
 if(s.points.isEmpty()) return;
 p.setPen(Qt::NoPen);p.setBrush(s.color);
 auto radius=[&s](const StrokePoint &v){return qMax<qreal>(0.35,s.baseWidth*v.pressure*0.5);};
 if(s.points.size()==1){auto v=s.points.first();qreal r=radius(v);p.drawEllipse(v.position,r,r);return;}
 for(qsizetype i=1;i<s.points.size();++i){
  const auto &a=s.points.at(i-1);const auto &b=s.points.at(i);
  qreal ra=radius(a),rb=radius(b);QPointF d=b.position-a.position;
  qreal len=std::hypot(d.x(),d.y());if(len<0.001)continue;
  QPointF n(-d.y()/len,d.x()/len);QPolygonF poly;
  poly<<a.position+n*ra<<b.position+n*rb<<b.position-n*rb<<a.position-n*ra;
  p.drawPolygon(poly);p.drawEllipse(a.position,ra,ra);p.drawEllipse(b.position,rb,rb);
 }
}
void DrawingCanvas::rebuildFinishedLayer(){
 if(finishedLayer_.size()!=size())finishedLayer_=QPixmap(size());
 finishedLayer_.fill(Qt::transparent);QPainter p(&finishedLayer_);p.setRenderHint(QPainter::Antialiasing);
 for(const auto &s:strokes_)drawStroke(p,s);
}
void DrawingCanvas::undo(){if(!strokes_.isEmpty()){strokes_.removeLast();rebuildFinishedLayer();update();}}
void DrawingCanvas::clear(){strokes_.clear();current_=Stroke{};drawing_=false;if(finishedLayer_.size()!=size())finishedLayer_=QPixmap(size());finishedLayer_.fill(Qt::transparent);update();}
void DrawingCanvas::resizeEvent(QResizeEvent *e){QWidget::resizeEvent(e);rebuildFinishedLayer();}
void DrawingCanvas::appendPoint(const QPointF &p,qreal pressure){
 if(!drawing_)return;
 if(!current_.points.isEmpty()&&QLineF(current_.points.constLast().position,p).length()<0.55)return;
 QRectF dirty=current_.points.isEmpty()?QRectF(p,QSizeF(1,1)):QRectF(current_.points.constLast().position,p).normalized();
 current_.points.append({p,qBound<qreal>(0.06,pressure,1.0)});
 update(dirty.adjusted(-penWidth_*2,-penWidth_*2,penWidth_*2,penWidth_*2).toAlignedRect());
}
void DrawingCanvas::eraseAt(const QPointF &p){
 qreal r=qMax<qreal>(10,penWidth_*1.5);bool changed=false;
 for(qsizetype i=strokes_.size()-1;i>=0;--i){
  const auto &s=strokes_.at(i);if(s.points.isEmpty())continue;
  QRectF bounds(s.points.first().position,QSizeF(1,1));QPainterPath path(s.points.first().position);
  for(qsizetype j=1;j<s.points.size();++j){auto q=s.points.at(j).position;bounds|=QRectF(q,QSizeF(1,1));path.lineTo(q);}
  if(!bounds.adjusted(-r-s.baseWidth,-r-s.baseWidth,r+s.baseWidth,r+s.baseWidth).contains(p))continue;
  QPainterPathStroker st;st.setWidth(2*r+s.baseWidth);st.setCapStyle(Qt::RoundCap);st.setJoinStyle(Qt::RoundJoin);
  if(st.createStroke(path).contains(p)){strokes_.removeAt(i);changed=true;}
 }
 if(changed){rebuildFinishedLayer();update();}
}
void DrawingCanvas::paintEvent(QPaintEvent *e){
 QPainter p(this);p.setRenderHint(QPainter::Antialiasing);p.setClipRegion(e->region());
 if(!finishedLayer_.isNull())p.drawPixmap(0,0,finishedLayer_);
 if(drawing_&&!eraser_)drawStroke(p,current_);
}
void DrawingCanvas::mousePressEvent(QMouseEvent *e){
 if(e->button()!=Qt::LeftButton)return;drawing_=true;
 if(eraser_){eraseAt(e->position());return;}
 current_=Stroke{{StrokePoint{e->position(),1.0}},penColor_,penWidth_};
 update(QRect(e->position().toPoint()-QPoint(16,16),QSize(32,32)));
}
void DrawingCanvas::mouseMoveEvent(QMouseEvent *e){
 if(!drawing_||!(e->buttons()&Qt::LeftButton))return;
 if(eraser_)eraseAt(e->position());else appendPoint(e->position(),1.0);
}
void DrawingCanvas::mouseReleaseEvent(QMouseEvent *e){
 if(e->button()!=Qt::LeftButton||!drawing_)return;
 if(!eraser_){appendPoint(e->position(),1.0);if(!current_.points.isEmpty()){
  strokes_.append(current_);QPainter p(&finishedLayer_);p.setRenderHint(QPainter::Antialiasing);drawStroke(p,current_);
 }}
 current_=Stroke{};drawing_=false;update();
}
void DrawingCanvas::tabletEvent(QTabletEvent *e){
 QPointF p=e->position();qreal pressure=qBound<qreal>(0.06,e->pressure(),1.0);
 if(e->type()==QEvent::TabletPress){
  drawing_=true;if(eraser_)eraseAt(p);else{
   current_=Stroke{{StrokePoint{p,pressure}},penColor_,penWidth_};
   int r=int(penWidth_*pressure+4);update(QRect(p.toPoint()-QPoint(r,r),QSize(2*r,2*r)));
  }
 }else if(e->type()==QEvent::TabletMove&&drawing_){
  if(eraser_)eraseAt(p);else appendPoint(p,pressure);
 }else if(e->type()==QEvent::TabletRelease&&drawing_){
  if(!eraser_){appendPoint(p,pressure);if(!current_.points.isEmpty()){
   strokes_.append(current_);QPainter painter(&finishedLayer_);painter.setRenderHint(QPainter::Antialiasing);drawStroke(painter,current_);
  }}
  current_=Stroke{};drawing_=false;update();
 }
 e->accept();
}