#include "viewport.h"
#include "objmesh.h"
#include "objmeshtools.h"

namespace ViewportTool {

Viewport::Viewport(Camera *camera, QWidget *parent): QOpenGLWidget(parent), m_camera(camera)
{
}

Viewport::~Viewport()
{
    delete m_vertexBuffer;
    delete m_shader;
    delete m_context;
}

bool Viewport::addObject(QVector<QVector3D> &vertices, QVector<int> &polygonVertexIndices, QVector<int> &polygonStart)
{
    QVector<int> triangleVertexIndices = ObjReader::buildTriangleVertexIndices(polygonVertexIndices, polygonStart);
    QVector<float> triangleVertexCoords = ObjReader::packTriangleVertexCoords(vertices, triangleVertexIndices);

    m_vertexBuffer = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
    if(!m_vertexBuffer->create()){
        return false;
    }
    if(!m_vertexBuffer->bind())
        return false;
    int dataSize = triangleVertexCoords.size() * sizeof(float);
    m_nVertices = triangleVertexCoords.size() / 3;
    m_vertexBuffer->allocate(triangleVertexCoords.constData(), dataSize);
    m_vertexBuffer->release();
    return true;
}

QOpenGLShaderProgram *Viewport::createShaderProgram(QString vertexShaderFileName, QString fragmentShaderFileName)
{
    QOpenGLShaderProgram *shader = new QOpenGLShaderProgram();
    if (!shader->addShaderFromSourceFile(QOpenGLShader::Vertex, vertexShaderFileName)) {
        delete shader;
        return nullptr;
    }

    if (!shader->addShaderFromSourceFile(QOpenGLShader::Fragment, fragmentShaderFileName)) {
        delete shader;
        return nullptr;
    }

    if (!shader->link()) {
        delete shader;
        return nullptr;
    }

    return shader;
}


void Viewport::initializeGL()
{
    QString vertexShaderFileName = "../../../ObjReader/viewport/VertexShader.vert";
    QString fragmentShaderFileName = "../../../ObjReader/viewport/FragmentShader.frag";
    m_shader = createShaderProgram(vertexShaderFileName, fragmentShaderFileName);
    Q_ASSERT(m_shader != nullptr);
}

void Viewport::resizeGL(int width, int height)
{
    glViewport(0, 0, width, height);
}

void Viewport::paintGL()
{
    glClearColor(0.5, 0.5, 0.5, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if(this->context() && m_vertexBuffer){
        Q_ASSERT((width() != 0) && (height() != 0));

        if (!m_shader->bind())
            qFatal("Can not bind shader");

        m_shader->setUniformValue("modelViewMatrix", m_camera->viewMatrix());
        m_shader->setUniformValue("projectionMatrix", m_camera->projectionMatrix(aspectRatio()));

        if (!m_vertexBuffer->bind())
            qFatal("Can not bind vertex buffer");
        m_shader->setAttributeBuffer("vertex", GL_FLOAT, 0, 3, 0); // добавляем вершинный атрибут
        m_shader->enableAttributeArray("vertex");
        m_vertexBuffer->release();

        glDrawArrays(GL_TRIANGLES, 0, m_nVertices);
        //glDrawArrays(GL_LINE_LOOP, 0, m_nVertices);

        m_shader->disableAttributeArray("vertex");
        m_shader->release();
    }
}

float Viewport::aspectRatio() const
{
    Q_ASSERT((width() != 0) && (height() != 0));
    return width() / float(height());
}

}
