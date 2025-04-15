#include <QtCore>
#include <QDebug>
#include <QTest>
#include "objmesh.h"
#include "objmeshtest.h"
#include "objmeshtools.h"

QTextStream cout(stdout, QIODevice::WriteOnly);

int main(int argc, char** argv)
{
    Q_UNUSED(argc)
    Q_UNUSED(argv)

    ObjReaderTest::ObjMeshTest tests;
    QTest::qExec(&tests);

    QString testcase(R"(v 0.000000 2.000000 2.000000
                        v 0.000000 0.000000 2.000000
                        v 2.000000 0.000000 2.000000
                        v 2.000000 2.000000 2.000000
                        v 0.000000 2.000000 0.000000
                        v 0.000000 0.000000 0.000000
                        v 2.000000 0.000000 0.000000
                        v 2.000000 2.000000 0.000000
                        # 8 vertices

                        g front_cube
                        f 1 2 3 4
                        g back_cube
                        f 8 7 6 5
                        g right_cube
                        f 4 3 7 8
                        g top_cube
                        f 5 1 4 8
                        g left_cube
                        f 5 6 2 1
                        g bottom_cube
                        f 2 6 7 1
                        # 6 elements)");
//     QString testcase(R"(
// v 0 0 0
// v 0 0 0
// v 0 0 0
// # vt 1 1
// vn 1 1 1
// f 1//2 2//2 3//2)");
    QTextStream stream(&testcase);
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = "/home/user/Downloads/ObjTortureV1/ObjTorture/rapidobj/mario.obj";

    bool f = ObjReader::read(stream, mesh, message);

    cout << "result: " << f << " " << message << " " <<Qt::endl;
    if(!f)
        qDebug() << message;
    cout << mesh.geometricVertices.size() << " " << mesh.polygonVertexIndices.size() << " " << Qt::endl;
    cout << QString("group count %1 ").arg(mesh.startGroupPolygonIndices.size()-1) << Qt::endl;
    cout << "geometricVertices" << Qt::endl;
    for (auto it = mesh.geometricVertices.begin(); it != mesh.geometricVertices.end(); ++it) {
        cout << QString("%1 %2 %3").arg(it->x()).arg(it->y()).arg(it->z()) << Qt::endl;
    }
    cout << "textureVertices" << Qt::endl;
    for (auto it = mesh.textureVertices.begin(); it != mesh.textureVertices.end(); ++it) {
        cout << QString("%1 %2").arg(it->x()).arg(it->y()) << Qt::endl;
    }
    cout << "polygonVertexIndices" << Qt::endl;
    for (auto it = mesh.polygonVertexIndices.begin(); it != mesh.polygonVertexIndices.end(); ++it) {
        cout << *it << " ";
    }
    cout << Qt::endl;
    cout << "polygonTextureVertexIndices" << Qt::endl;
    for (auto it = mesh.polygonTextureVertexIndices.begin(); it != mesh.polygonTextureVertexIndices.end(); ++it) {
        cout << *it << " ";
    }
    cout << Qt::endl;
    cout << "polygonGroupIndex" << Qt::endl;
    for (auto it = mesh.polygonGroupIndex.begin(); it != mesh.polygonGroupIndex.end(); ++it) {
        cout << *it << Qt::endl;
    }
    cout << "groupName" << Qt::endl;
    for (auto it = mesh.polyonGroupNames.begin(); it != mesh.polyonGroupNames.end(); ++it) {
        cout << *it << Qt::endl;
    }
}





