#ifndef CAMERA_H
#define CAMERA_H

#include <QVector2D>
#include <QVector3D>
#include <QQuaternion>
#include <QMatrix4x4>

namespace ViewportTool {
class Camera
{
public:
    Camera(
        const QVector3D &origin,
        const QQuaternion &rotation,
        const QVector3D &target
        );
    QMatrix4x4 viewMatrix() const;
    QMatrix4x4 projectionMatrix(const float aspectRatio) const;
    QQuaternion rataion() const;
    void zooming(float distance);
    void doRotation(QQuaternion rotation);
protected:
    const float m_fovY = 45;
    const float m_zNear = 0.001;
    const float m_zFar = 1000;
    QVector3D m_origin;
    QQuaternion m_rotation;
    QVector3D m_target;
    QMatrix4x4 cameraToWorldMatrix() const;
};
}
#endif // CAMERA_H
