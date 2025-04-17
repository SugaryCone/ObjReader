#include "drawablewireframe.h"
namespace ViewportTool
{

DrawableWireframe::DrawableWireframe(QVector<float> triangleVertexCoords,QVector<float> triangleNormalCoords, QOpenGLShaderProgram *shader)
    :DrawableMesh(triangleVertexCoords, triangleNormalCoords, shader)
{
}

void DrawableWireframe::draw(QMatrix4x4 viewMatrix, QMatrix4x4 projectionMtrix)
{
    if (!m_shader->bind())
        qFatal("Can not bind shader");

    m_shader->setUniformValue("modelViewMatrix", viewMatrix);
    m_shader->setUniformValue("projectionMatrix", projectionMtrix);

    if (!m_vertexBuffer->bind())
        qFatal("Can not bind vertex buffer");
    m_shader->setAttributeBuffer("vertex", GL_FLOAT, 0, 3, 0);
    m_shader->enableAttributeArray("vertex");
    m_vertexBuffer->release();
    glPolygonMode(GL_FRONT, GL_LINE);
    glPolygonMode(GL_BACK, GL_LINE);
    glDrawArrays(GL_TRIANGLES, 0, m_nVertices);
    glPolygonMode(GL_FRONT, GL_FILL);
    glPolygonMode(GL_BACK, GL_FILL);
    m_shader->disableAttributeArray("vertex");
    m_shader->release();
}

}
