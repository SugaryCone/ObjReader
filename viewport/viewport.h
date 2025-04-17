#ifndef VIEWPORT_H
#define VIEWPORT_H

#include <QDebug>

#include <QObject>
#include <QOpenGLWidget>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLFunctions>
#include <QtCore>
#include <QVector>
#include <QString>
#include <QVector3D>
#include <QVector2D>

#include "camera.h"
#include "drawableobject.h"

namespace ViewportTool
{
class Viewport : public QOpenGLWidget
{
    Q_OBJECT

    Camera *m_camera = nullptr;
    QOpenGLBuffer *m_vertexBuffer = nullptr;
    QOpenGLShaderProgram *m_shader = nullptr;
    QOpenGLShaderProgram *m_wireframe_shader = nullptr;
    int m_nVertices;
public:
    explicit Viewport(Camera *camera, QWidget *parent = nullptr);
    ~Viewport();
    Viewport(const Viewport &other) = delete;
    Viewport(Viewport &&other) = delete;
    Viewport &operator=(const Viewport &other) = delete;
    Viewport &operator=(Viewport &&other) = delete;

    bool addObject(
        QVector<float> triangleVertexCoords,
        QVector<float> triangleNormalCoords,
        QOpenGLShaderProgram *shader = nullptr);
protected:
    void initializeGL() override;
    void resizeGL(int width, int height) override;
    void paintGL() override;
    bool checkOpenGLError();
    QVector<DrawableObject*>  m_drawableObjects;
    float aspectRatio() const;
};


QOpenGLShaderProgram *createShaderProgram(
    QString vertexShaderFileName,
    QString fragmentShaderFileName);
}
#endif // VIEWPORT_H
