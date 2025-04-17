#include "viewport.h"
#include "objmesh.h"
#include "objmeshtools.h"
#include "drawablemesh.h"
#include "drawableobject.h"
#include "drawablewireframe.h"

namespace ViewportTool {

Viewport::Viewport(Camera *camera, QWidget *parent): QOpenGLWidget(parent), m_camera(camera)
{
}

Viewport::~Viewport()
{
    delete m_vertexBuffer;
    delete m_shader;
    delete m_wireframe_shader;
}

bool Viewport::addObject(QVector<float> triangleVertexCoords, QVector<float> triangleNormalCoords, QOpenGLShaderProgram *shader)
{
    if(shader == nullptr)
        shader = m_shader;
    DrawableObject *dMesh = new DrawableMesh(triangleVertexCoords, triangleNormalCoords, shader);
    m_drawableObjects.append(dMesh);
    DrawableObject *dWireframe = new DrawableWireframe(triangleVertexCoords, triangleNormalCoords, m_wireframe_shader);
    m_drawableObjects.append(dWireframe);
    return true;
}

void Viewport::initializeGL()
{
    QString vertexShaderFileName = "../../../ObjReader/viewport/VertexShader.vert";
    QString fragmentShaderFileName = "../../../ObjReader/viewport/FragmentShader.frag";
    m_shader = createShaderProgram(vertexShaderFileName, fragmentShaderFileName);
    Q_ASSERT(m_shader != nullptr);

    QString wireframeVertexShaderFileName = "../../../ObjReader/viewport/WireframeShader/VertexShader.vert";
    QString wireframeFragmentShaderFileName = "../../../ObjReader/viewport/WireframeShader/FragmentShader.frag";
    m_wireframe_shader = createShaderProgram(wireframeVertexShaderFileName, wireframeFragmentShaderFileName);
    Q_ASSERT(m_wireframe_shader != nullptr);
}

void Viewport::resizeGL(int width, int height)
{
    glViewport(0, 0, width, height);
}

void Viewport::paintGL()
{
    glClearColor(0.5, 0.5, 0.5, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if(this->context()){
        for(DrawableObject *object : m_drawableObjects){
            object->draw(m_camera->viewMatrix(), m_camera->projectionMatrix(aspectRatio()));
        }
    }
}

float Viewport::aspectRatio() const
{
    Q_ASSERT((width() != 0) && (height() != 0));
    return width() / float(height());
}

QOpenGLShaderProgram *createShaderProgram(QString vertexShaderFileName, QString fragmentShaderFileName)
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

}
