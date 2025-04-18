#include "viewport.h"
#include "ObjReader/objmesh.h"
#include "ObjReader/objmeshtools.h"
#include "drawablemesh.h"
#include "drawableobject.h"

namespace ViewportTool {

Viewport::Viewport(Camera *camera, QWidget *parent): QOpenGLWidget(parent), m_camera(camera)
{
}

Viewport::~Viewport()
{
    delete m_vertexBuffer;
    delete m_shader;
    delete m_wireframe_shader;
    for(DrawableObject *object : m_drawableObjects){
        delete object;
    }
}

//! REVIEW принимаем объект на вход
bool Viewport::addObject(
    const QVector<float> &triangleVertexCoords,
    const QVector<float> &triangleNormalCoords,
    QOpenGLShaderProgram *shader)
{
    if(shader == nullptr)
        shader = m_shader;
    DrawableObject *dMesh = new DrawableMesh(triangleVertexCoords, triangleNormalCoords, shader);
    m_drawableObjects.append(dMesh);
    return true;
}

void Viewport::initializeGL()
{
    QString vertexShaderFileName = "../../Viewport/VertexShader.vert";
    QString fragmentShaderFileName = "/home/user/gitQtRepos/viewport/ObjReader/Viewport/FragmentShader.frag";
    m_shader = createShaderProgram(vertexShaderFileName, fragmentShaderFileName);
    Q_ASSERT(m_shader != nullptr);

    QString wireframeVertexShaderFileName = "../../Viewport/WireframeShader/VertexShader.vert";
    QString wireframeFragmentShaderFileName = "../../Viewport/WireframeShader/FragmentShader.frag";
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
