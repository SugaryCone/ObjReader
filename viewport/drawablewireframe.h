#ifndef DRAWABLEWIREFRAME_H
#define DRAWABLEWIREFRAME_H
#include "drawablemesh.h"
namespace ViewportTool
{
class DrawableWireframe: public DrawableMesh
{
public:
    DrawableWireframe(QVector<float> triangleVertexCoords, QOpenGLShaderProgram *shader);
    void draw(QMatrix4x4 viewMatrix, QMatrix4x4 projectionMtrix) override;
};
}
#endif // DRAWABLEWIREFRAME_H
