#ifndef DRAWABLEMESH_H
#define DRAWABLEMESH_H
#include "viewport/drawableobject.h"
namespace ViewportTool
{

class DrawableMesh: public DrawableObject
{
public:
    DrawableMesh(
        QVector<float> triangleVertexCoords,
        QVector<float> triangleNormalCoords,
        QOpenGLShaderProgram *shader);
    virtual ~DrawableMesh();
    DrawableMesh(const DrawableMesh &other) = delete;
    DrawableMesh(DrawableMesh &&other) = delete;
    DrawableMesh &operator=(const DrawableMesh &other) = delete;
    DrawableMesh &operator=(DrawableMesh &&other) = delete;
    void draw(QMatrix4x4 viewMatrix, QMatrix4x4 projectionMtrix) override;
protected:
    QOpenGLBuffer *m_vertexBuffer = nullptr;
    QOpenGLBuffer *m_normalBuffer = nullptr;
    QOpenGLShaderProgram *m_shader = nullptr;

    int m_nVertices = 0;
};

}
#endif // DRAWABLEMESH_H
