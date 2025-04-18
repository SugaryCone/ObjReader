#ifndef DRAWABLEMESH_H
#define DRAWABLEMESH_H

#include "viewport/drawableobject.h"

namespace ViewportTool {

class DrawableMesh: public DrawableObject
{
public:
    //! REVIEW: если переменная хранит плоские координаты, надо писать об этом явно в названии
    //! REVIEW: const &
    DrawableMesh(
        const QVector<float> &triangleFlatVertexCoords,
        const QVector<float> &triangleFlatNormalCoords,
        QOpenGLShaderProgram *shader);
    ~DrawableMesh() override;
    DrawableMesh(const DrawableMesh &other) = delete;
    DrawableMesh(DrawableMesh &&other) = delete;
    DrawableMesh &operator=(const DrawableMesh &other) = delete;
    DrawableMesh &operator=(DrawableMesh &&other) = delete;
    void draw(const QMatrix4x4 &viewMatrix, const QMatrix4x4 &projectionMtrix) override;
protected:
    QOpenGLBuffer *m_vertexBuffer = nullptr;
    QOpenGLBuffer *m_normalBuffer = nullptr;
    QOpenGLShaderProgram *m_shader = nullptr;

    int m_nVertices = 0;
};

}
#endif // DRAWABLEMESH_H
