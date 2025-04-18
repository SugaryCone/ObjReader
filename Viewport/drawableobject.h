#ifndef DRAWABLEOBJECT_H
#define DRAWABLEOBJECT_H

#include <QOpenGLWidget>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLFunctions>

namespace ViewportTool {

class DrawableObject
{
public:
    virtual ~DrawableObject() = default;
    virtual void draw(const QMatrix4x4 &viewMatrix, const QMatrix4x4 &projectionMtrix) = 0;
};

}
#endif // DRAWABLEOBJECT_H
