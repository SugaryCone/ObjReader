#include "drawablemesh.h"

namespace ViewportTool
{

ViewportTool::DrawableMesh::DrawableMesh(QVector<float> triangleVertexCoords, QOpenGLShaderProgram *shader):DrawableObject()
{
    m_shader = shader;

    m_vertexBuffer = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    if(m_vertexBuffer->create()){
        if(!m_vertexBuffer->bind())
            return;
        int dataSize = triangleVertexCoords.size() * sizeof(float);
        m_nVertices = triangleVertexCoords.size() / 3;
        m_vertexBuffer->allocate(triangleVertexCoords.constData(), dataSize);
        m_vertexBuffer->release();
    }
}

ViewportTool::DrawableMesh::~DrawableMesh()
{
    delete m_vertexBuffer;
    delete m_normalBuffer;
}

void DrawableMesh::draw(QMatrix4x4 viewMatrix, QMatrix4x4 projectionMtrix){
    if (!m_shader->bind())
        qFatal("Can not bind shader");

    m_shader->setUniformValue("modelViewMatrix", viewMatrix);
    m_shader->setUniformValue("projectionMatrix", projectionMtrix);

    if (!m_vertexBuffer->bind())
        qFatal("Can not bind vertex buffer");
    m_shader->setAttributeBuffer("vertex", GL_FLOAT, 0, 3, 0);
    m_shader->enableAttributeArray("vertex");
    m_vertexBuffer->release();

    glDrawArrays(GL_TRIANGLES, 0, m_nVertices);

    m_shader->disableAttributeArray("vertex");
    m_shader->release();
}

}
