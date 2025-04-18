#include "drawablemesh.h"

namespace ViewportTool {

// static ViewportTool::DrawableMesh *ViewportTool::DrawableMesh::fromMeshData(QVector<float> triangleVertexCoords, QVector<float> triangleNormalCoords, errorMessage)
// ViewportTool::DrawableMesh(/*only fields*/)

ViewportTool::DrawableMesh::DrawableMesh(
    const QVector<float> &triangleFlatVertexCoords,
    const QVector<float> &triangleFlatNormalCoords,
    QOpenGLShaderProgram *shader)
{
    //ПЕРЕПИСАТЬ
    m_shader = shader;

    m_vertexBuffer = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    if(m_vertexBuffer->create()){
        if(!m_vertexBuffer->bind()){
            qDebug() << "m_vertexBuffer bind error";
            return;
        }
        int dataSize = triangleFlatVertexCoords.size() * sizeof(float);
        m_nVertices = triangleFlatVertexCoords.size() / 3;
        m_vertexBuffer->allocate(triangleFlatVertexCoords.constData(), dataSize);
        m_vertexBuffer->release();
    }
    m_normalBuffer = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    if(m_normalBuffer->create()){
        if(!m_normalBuffer->bind()){
            qDebug() << "m_normalBuffer bind error";
            return;
        }
        int dataSize = triangleFlatNormalCoords.size() * sizeof(float);
        m_normalBuffer->allocate(triangleFlatNormalCoords.constData(), dataSize);
        m_normalBuffer->release();
    } else
        qDebug() << "m_normalBuffer bind create error";
}

ViewportTool::DrawableMesh::~DrawableMesh()
{
    delete m_vertexBuffer;
    delete m_normalBuffer;
}

void DrawableMesh::draw(
    const QMatrix4x4 &viewMatrix,
    const QMatrix4x4 &projectionMtrix)
{
    glEnable(GL_DEPTH_TEST);

    Q_ASSERT(m_shader->bind());
    m_shader->setUniformValue("modelViewMatrix", viewMatrix);
    m_shader->setUniformValue("normalMatrix", viewMatrix.inverted().transposed());
    m_shader->setUniformValue("projectionMatrix", projectionMtrix);

    Q_ASSERT(m_vertexBuffer->bind());
    m_shader->setAttributeBuffer("vertex", GL_FLOAT, 0, 3, 0);
    m_shader->enableAttributeArray("vertex");
    m_vertexBuffer->release();

    Q_ASSERT(m_normalBuffer->bind());
    m_shader->setAttributeBuffer("normal", GL_FLOAT, 0, 3, 0);
    m_shader->enableAttributeArray("normal");
    m_vertexBuffer->release();

    glDrawArrays(GL_TRIANGLES, 0, m_nVertices);

    m_shader->disableAttributeArray("vertex");
    m_shader->disableAttributeArray("normal");
    m_shader->release();
}

}
