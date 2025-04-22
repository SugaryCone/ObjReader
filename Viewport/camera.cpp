#include "camera.h"

#include <cmath>

namespace ViewportTool {

Camera::Camera(const QVector3D &origin, const QQuaternion &rotation, const QVector3D &target):
    m_origin(origin), m_rotation(rotation), m_target(target)
{
}

QMatrix4x4 Camera::viewMatrix() const
{
    bool isInvOk = true;
    const QMatrix4x4 worldToCamera = cameraToWorldMatrix().inverted(&isInvOk);
    Q_ASSERT(isInvOk);
    return worldToCamera;
}

QMatrix4x4 Camera::projectionMatrix(const float aspectRatio) const
{
    const float deg = m_fovY / 180 * M_PI;
    const float ySide = m_zNear * tan(deg / 2);
    const float xMax = ySide * aspectRatio;
    const float yMax = ySide;
    const float xMin = -xMax;
    const float yMin = -yMax;
    QMatrix4x4 projectionMatrix;
    projectionMatrix.frustum(xMin, xMax, yMin, yMax, m_zNear, m_zFar);
    return projectionMatrix;
}

QQuaternion Camera::rataion() const
{
    return m_rotation;
}

void Camera::zooming(float distance)
{
    float currentZ = m_origin.z();
    m_origin.setZ(currentZ + distance);
}

void Camera::doRotation(QQuaternion rotation)
{
    m_rotation = rotation;
}

QMatrix4x4 Camera::cameraToWorldMatrix() const
{
    QMatrix4x4 matrix;
    matrix.translate(m_target);
    matrix.rotate(m_rotation);
    matrix.translate(m_origin);
    return matrix;
}

}
