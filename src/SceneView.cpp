#include "SceneView.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPolygonF>

SceneView::SceneView(QWidget *p):QOpenGLWidget(p){
    setMinimumSize(240,180);
    setFocusPolicy(Qt::StrongFocus);
}
void SceneView::initializeGL(){
    initializeOpenGLFunctions();
    glClearColor(0.105f,0.115f,0.13f,1.f);
}
void SceneView::paintGL(){
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing,true);
    p.translate(width()/2+pan.x(),height()/2+pan.y());
    p.scale(zoom,zoom);

    // Lightweight pseudo-3D editor view: a real, visible starter baseplate.
    const qreal sx=22, sy=11, thickness=13;
    auto project=[](qreal x,qreal z){return QPointF((x-z)*22,(x+z)*11);};
    const QPointF a=project(-10,-10), b=project(10,-10), c=project(10,10), d=project(-10,10);
    QPolygonF side; side<<d<<c<<QPointF(c.x(),c.y()+thickness)<<QPointF(d.x(),d.y()+thickness);
    p.setPen(QPen(QColor("#343a43"),1.2));p.setBrush(QColor("#555d68"));p.drawPolygon(side);
    QPolygonF front; front<<b<<c<<QPointF(c.x(),c.y()+thickness)<<QPointF(b.x(),b.y()+thickness);
    p.setBrush(QColor("#414852"));p.drawPolygon(front);
    QPolygonF top;top<<a<<b<<c<<d;
    p.setPen(QPen(QColor("#8c96a4"),1.4));p.setBrush(QColor("#8b929c"));p.drawPolygon(top);

    // Tile seams on the plate top.
    p.setPen(QPen(QColor("#727b87"),0.8));
    for(int i=-9;i<=9;i+=2){
        QPolygonF line1;line1<<project(i,-10)<<project(i,10);p.drawPolyline(line1);
        QPolygonF line2;line2<<project(-10,i)<<project(10,i);p.drawPolyline(line2);
    }
    // Small studs on the top surface.
    p.setPen(QPen(QColor("#9ba3ad"),0.7));p.setBrush(QColor("#aab1ba"));
    for(int x=-9;x<=9;x+=2)for(int z=-9;z<=9;z+=2){
        QPointF q=project(x,z);p.drawEllipse(QRectF(q.x()-1.5,q.y()-1.5,3,3));
    }
    // Axis marker and simple viewport labels.
    p.setPen(QPen(QColor("#d36b6b"),2));p.drawLine(project(-12,0),project(12,0));
    p.setPen(QPen(QColor("#70b88a"),2));p.drawLine(project(0,-12),project(0,12));
    p.resetTransform();p.setPen(QColor("#d9dee7"));
    p.drawText(12,22,"Baseplate — starter scene");
    p.setPen(QColor("#9aa4b2"));p.drawText(12,height()-12,"Middle mouse: pan   •   Wheel: zoom");
    p.end();
}
void SceneView::mousePressEvent(QMouseEvent *e){last=e->position().toPoint();}
void SceneView::mouseMoveEvent(QMouseEvent *e){if(e->buttons()&Qt::MiddleButton){pan+=e->position().toPoint()-last;update();}last=e->position().toPoint();}
void SceneView::wheelEvent(QWheelEvent *e){zoom=qBound(.2f,zoom*(e->angleDelta().y()>0?1.12f:.89f),4.f);update();}
