#include "SceneView.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
SceneView::SceneView(QWidget *p):QOpenGLWidget(p){setMinimumSize(240,180);setFocusPolicy(Qt::StrongFocus);}
void SceneView::initializeGL(){initializeOpenGLFunctions();glClearColor(0.105f,0.115f,0.13f,1.f);}
void SceneView::paintGL(){
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    QPainter p(this); p.setRenderHint(QPainter::Antialiasing,false);
    p.translate(width()/2+pan.x(),height()/2+pan.y()); p.scale(zoom,zoom);
    QPen grid(QColor(48,54,62)); grid.setWidthF(1.0/zoom); p.setPen(grid);
    for(int x=-1200;x<=1200;x+=25)p.drawLine(x,-1200,x,1200);
    for(int y=-1200;y<=1200;y+=25)p.drawLine(-1200,y,1200,y);
    QPen axisX(QColor(190,75,75)); axisX.setWidthF(1.6/zoom);p.setPen(axisX);p.drawLine(-1200,0,1200,0);
    QPen axisY(QColor(75,170,100));axisY.setWidthF(1.6/zoom);p.setPen(axisY);p.drawLine(0,-1200,0,1200);
    p.resetTransform();p.setPen(QColor(190,195,205));p.drawText(12,22,"Viewport foundation — scene geometry not loaded yet");p.end();
}
void SceneView::mousePressEvent(QMouseEvent *e){last=e->position().toPoint();}
void SceneView::mouseMoveEvent(QMouseEvent *e){if(e->buttons()&Qt::MiddleButton){pan+=e->position().toPoint()-last;update();}last=e->position().toPoint();}
void SceneView::wheelEvent(QWheelEvent *e){zoom=qBound(.2f,zoom*(e->angleDelta().y()>0?1.12f:.89f),4.f);update();}
