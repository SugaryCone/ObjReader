#include "camera.h"

namespace ViewportTool
{

Camera::Camera(const QVector3D &origin, const QQuaternion &rotation, const QVector3D &target):
    m_origin(origin), m_rotation(rotation), m_target(target)
{
}

QMatrix4x4 Camera::viewMatrix() const
{
    QMatrix4x4 worldToCamera = cameraToWorldMatrix().inverted();
    return worldToCamera;
}

QMatrix4x4 Camera::projectionMatrix(float aspectRatio) const
{
    float deg = m_fovY / 180 * M_PI;
    float ySide = m_zNear * tan(deg / 2);
    float xMax = ySide * aspectRatio;
    float yMax = ySide;
    float xMin = -xMax;
    float yMin = -yMax;
    QMatrix4x4 projectionMatrix;
    projectionMatrix.frustum(xMin, xMax, yMin, yMax, m_zNear, m_zFar);
    return projectionMatrix;
}

QMatrix4x4 Camera::cameraToWorldMatrix() const
{
    QMatrix4x4 m;
    m.translate(m_target);
    m.rotate(m_rotation);
    m.translate(m_origin);
    return m;
}


}
