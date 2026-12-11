#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QPoint>
class SceneView : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT
public: explicit SceneView(QWidget *parent=nullptr);
protected:
    void initializeGL() override; void paintGL() override;
    void mousePressEvent(QMouseEvent*) override; void mouseMoveEvent(QMouseEvent*) override;
    void wheelEvent(QWheelEvent*) override;
private: QPoint last; float zoom=1.0f; QPoint pan;
};
