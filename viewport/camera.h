#ifndef CAMERA_H
#define CAMERA_H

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

namespace ViewportTool
{
class Camera
{
public:
    Camera(
        const QVector3D &origin,
        const QQuaternion &rotation,
        const QVector3D &target
        );
    QMatrix4x4 viewMatrix() const;
    QMatrix4x4 projectionMatrix(float aspectRatio) const;
protected:
    float m_fovY = 45;
    float m_zNear = 0.001;
    float m_zFar = 1000;
    QVector3D m_origin;
    QQuaternion m_rotation;
    QVector3D m_target;
    QMatrix4x4 cameraToWorldMatrix() const;
};
}
#endif // CAMERA_H
