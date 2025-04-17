#include "mainwindow.h"
#include <QDebug>

#include "objmesh.h"
#include "objmeshtools.h"

#include <QObject>
#include <QOpenGLWidget>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLFunctions>
#include <QtCore>
#include <QVector>
#include <QString>
#include <QVector3D>
#include <QVector2D>
#include <QMenu>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenuBar>

#include <QFileDialog>


MainWindow::MainWindow(QWidget *parent)
{
    setGeometry(0, 0, 612, 612);
    m_camera = new ViewportTool::Camera(QVector3D(0,0,10), QQuaternion(1, 0.3, 0.2, 0), QVector3D(0.5, 0.5, 0));
    m_viewport = new ViewportTool::Viewport(m_camera, this);
    m_viewport->resize(this->width(), this->height());

    setCentralWidget(m_viewport);

    QMenu *fileMenu = new QMenu("File");
    fileMenu->addAction("LadMesh", this, &MainWindow::loadMesh, QKeySequence::Open);
    menuBar()->addMenu(fileMenu);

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
    bool isOkRead = ObjReader::read(fileNames[0], mesh, message);
    //bool isOkRead = ObjReader::read("../../data/ObjTorture/rapidobj/mario.obj", mesh, message);
    //bool isOkRead = ObjReader::read("../../data/AlexScan.obj", mesh, message);
    if(!isOkRead){
        qDebug() << message;
        return;
    }
    QVector<int> triangleVertexIndices = ObjReader::buildTriangleVertexIndices(
                                                    mesh.polygonVertexIndices,
                                                    mesh.startPolygonVertexIndices);
    QVector<float> triangleVertexCoords = ObjReader::packTriangleVertexCoords(mesh.geometricVertices, triangleVertexIndices);
    QVector<float> triangleNormalCoords = ObjReader::buildTriangleNormal(mesh.geometricVertices, triangleVertexIndices);

    m_viewport->makeCurrent();
    m_viewport->addObject(triangleVertexCoords, triangleNormalCoords);
    m_viewport->update();
}
