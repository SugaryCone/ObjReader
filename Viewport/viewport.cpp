#include "viewport.h"
#include "drawableobject.h"

namespace ViewportTool {

Viewport::Viewport(Camera *camera, QWidget *parent): QOpenGLWidget(parent), m_camera(camera)
{
}

Viewport::~Viewport()
{
    delete m_vertexBuffer;
    ClearDrawableObjects();
}

void Viewport::ClearDrawableObjects()
{
    while(!m_drawableObjects.empty()) delete m_drawableObjects.back(), m_drawableObjects.pop_back();
}

bool Viewport::addObject(DrawableObject *dObject)
{
    m_drawableObjects.append(dObject);
    return true;
}

void Viewport::initializeGL()
{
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
