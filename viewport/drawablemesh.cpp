#include "drawablemesh.h"

namespace ViewportTool
{

ViewportTool::DrawableMesh::DrawableMesh(QVector<float> triangleVertexCoords, QVector<float> triangleNormalCoords, QOpenGLShaderProgram *shader):DrawableObject()
{
    //ПЕРЕПИСАТЬ
    m_shader = shader;

    m_vertexBuffer = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    if(m_vertexBuffer->create()){
        if(!m_vertexBuffer->bind()){
            qDebug() << "m_vertexBuffer bind error";
            return;
        }
        int dataSize = triangleVertexCoords.size() * sizeof(float);
        m_nVertices = triangleVertexCoords.size() / 3;
        m_vertexBuffer->allocate(triangleVertexCoords.constData(), dataSize);
        m_vertexBuffer->release();
    }
    m_normalBuffer = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    if(m_normalBuffer->create()){
        if(!m_normalBuffer->bind()){
            qDebug() << "m_normalBuffer bind error";
            return;
        }
        int dataSize = triangleNormalCoords.size() * sizeof(float);
        m_normalBuffer->allocate(triangleNormalCoords.constData(), dataSize);
        m_normalBuffer->release();
    } else
        qDebug() << "m_normalBuffer bind create error";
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
    m_shader->setUniformValue("normalMatrix", viewMatrix.inverted().transposed());
    m_shader->setUniformValue("projectionMatrix", projectionMtrix);

    if (!m_vertexBuffer->bind())
        qFatal("Can not bind vertex buffer");
    m_shader->setAttributeBuffer("vertex", GL_FLOAT, 0, 3, 0);
    m_shader->enableAttributeArray("vertex");
    m_vertexBuffer->release();

    if (!m_normalBuffer->bind())
        qFatal("Can not bind normal buffer");
    m_shader->setAttributeBuffer("normal", GL_FLOAT, 0, 3, 0);
    m_shader->enableAttributeArray("normal");
    m_vertexBuffer->release();

    glDrawArrays(GL_TRIANGLES, 0, m_nVertices);

    m_shader->disableAttributeArray("vertex");
    m_shader->disableAttributeArray("normal");
    m_shader->release();
}

}
