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

namespace ViewportTool
{
    class Viewport : public QOpenGLWidget
    {
        Q_OBJECT
        QOpenGLBuffer *m_vertexBuffer = nullptr;
        Camera *m_camera = nullptr;
        QOpenGLShaderProgram *m_shader = nullptr;
        QOpenGLContext *m_context = nullptr;
        int m_nVertices;
    public:
        explicit Viewport(Camera *camera, QWidget *parent = nullptr);
        ~Viewport();

        bool addObject(
            QVector<QVector3D> &vertices,
            QVector<int> &polygonVertexIndices,
            QVector<int> &polygonStart);
    protected:
        void initializeGL() override;
        void resizeGL(int width, int height) override;
        void paintGL() override;
        bool checkOpenGLError();

        float aspectRatio() const;

        QOpenGLShaderProgram *createShaderProgram(
            QString vertexShaderFileName,
            QString fragmentShaderFileName);
    };

}
#endif // VIEWPORT_H
