#include "mainwindow.h"
#include <QDebug>

#include "ObjReader/objmesh.h"
#include "ObjReader/objmeshtools.h"
#include "Viewport/drawableobject.h"
#include "Viewport/drawablemesh.h"

#include <QVector>
#include <QString>
#include <QMenu>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenuBar>


MainWindow::MainWindow(QWidget *parent)
{
    setGeometry(0, 0, 612, 612);
    m_camera = new ViewportTool::Camera(QVector3D(0,0,70), QQuaternion(1, 0, 0, 0), QVector3D(0, 0, 0));
    m_viewport = new ViewportTool::Viewport(m_camera, this);

    setCentralWidget(m_viewport);

    QMenu *fileMenu = new QMenu("File");
    fileMenu->addAction("Load Mesh", this, &MainWindow::loadMesh, QKeySequence::Open);
    fileMenu->addAction("Clear World", this, &MainWindow::clearWorld, QKeySequence::Delete);
    menuBar()->addMenu(fileMenu);
}

void MainWindow::wheelEvent(QWheelEvent *event)
{
    m_camera->zooming(-event->angleDelta().y()*0.1);
    m_viewport->update();
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    m_startMousePose = event->pos();
    m_navigationState = NavigationState::StartMove;
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    QPoint deltaMousePose = m_startMousePose - event->pos();
    float angleX = deltaMousePose.y();
    float angleY = deltaMousePose.x();
    QQuaternion RotationX = QQuaternion::fromAxisAndAngle(1, 0, 0, angleX);
    QQuaternion RotationY = QQuaternion::fromAxisAndAngle(0, 1, 0, angleY);
    QQuaternion newRotation = RotationX * m_camera->rataion() * RotationY;
    m_camera->doRotation(newRotation);
    m_startMousePose = event->pos();
    m_viewport->update();
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    m_navigationState = NavigationState::None;
}

MainWindow::~MainWindow()
{
    delete m_viewport;
    delete m_camera;
}

void MainWindow::loadMesh()
{
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::AnyFile);
    dialog.setNameFilter(tr("models (*.obj)"));
    dialog.setViewMode(QFileDialog::Detail);
    QStringList fileNames;
    if (dialog.exec())
        fileNames = dialog.selectedFiles();

    QString message;
    ObjReader::ObjMesh mesh;
    if (fileNames.empty()){
        return;
    }
    bool isOkRead = ObjReader::read(fileNames[0], mesh, message);
    if(!isOkRead){
        qDebug() << message;
        return;
    }
    QVector<int> triangleVertexIndices = ObjReader::buildTriangleVertexIndices(
                                                    mesh.polygonVertexIndices,
                                                    mesh.startPolygonVertexIndices);
    QVector<float> triangleFlatVertexCoords = ObjReader::packTriangleVertexCoordsToFlat(mesh.geometricVertices, triangleVertexIndices);
    QVector<float> triangleFlatNormalCoords = ObjReader::buildTriangleNormalOfFlatTriangleVertices(mesh.geometricVertices, triangleVertexIndices);


    QString vertexShaderFileName = ":/Viewport/VertexShader.vert";
    QString fragmentShaderFileName = ":/Viewport/FragmentShader.frag";
    QOpenGLShaderProgram *shader = ViewportTool::createShaderProgram(vertexShaderFileName, fragmentShaderFileName);
    Q_ASSERT(shader != nullptr);

    ViewportTool::DrawableObject *object = new ViewportTool::DrawableMesh(triangleFlatVertexCoords, triangleFlatNormalCoords, shader);
    m_viewport->makeCurrent();
    m_viewport->addObject(object);
    m_viewport->update();
}

void MainWindow::clearWorld()
{
    m_viewport->ClearDrawableObjects();
    m_viewport->update();
}
