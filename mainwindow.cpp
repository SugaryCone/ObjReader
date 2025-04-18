#include "mainwindow.h"
#include <QDebug>

#include "ObjReader/objmesh.h"
#include "ObjReader/objmeshtools.h"

#include <QVector>
#include <QString>
#include <QMenu>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenuBar>


MainWindow::MainWindow(QWidget *parent)
{
    setGeometry(0, 0, 612, 612);
    m_camera = new ViewportTool::Camera(QVector3D(0,5,70), QQuaternion(1, 0, 0.2, 0), QVector3D(0, 0, 0));
    m_viewport = new ViewportTool::Viewport(m_camera, this);

    setCentralWidget(m_viewport);

    QMenu *fileMenu = new QMenu("File");
    fileMenu->addAction("LoadMesh", this, &MainWindow::loadMesh, QKeySequence::Open);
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
    QVector<float> triangleVertexCoords = ObjReader::packTriangleVertexCoordsToFlat(mesh.geometricVertices, triangleVertexIndices);
    QVector<float> triangleNormalCoords = ObjReader::buildTriangleNormalOfFlatTriangleVertices(mesh.geometricVertices, triangleVertexIndices);

    m_viewport->makeCurrent();
    m_viewport->addObject(triangleVertexCoords, triangleNormalCoords);
    m_viewport->update();
}
