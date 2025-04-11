#include <QtCore>
#include <QDebug>
#include <QTest>
#include "objmesh.h"
#include "objmeshtest.h"

QTextStream cout(stdout, QIODevice::WriteOnly);

int main(int argc, char** argv)
{
    Q_UNUSED(argc)
    Q_UNUSED(argv)

    ObjReaderTest::ObjMeshTest tests;
    QTest::qExec(&tests);

    // int* A = nullptr;

    // Q_ASSERT((A != nullptr));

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
                        f 2 6 7 3
                        # 6 elements)");
    QString message;
    QTextStream stream(&testcase);
    ObjReader::ObjMesh mesh;
    bool f = ObjReader::read("/home/user/gitQtRepos/ObjReader/goodcase1.obj", mesh, message);

    cout << "result: " << f << " " << message << " " <<Qt::endl;
    if(!f)
        qDebug() << message;
    cout << mesh.geometricVertices.size() << " " << mesh.polygonVertexIndices.size() << " " << Qt::endl;


    // for (QVector<int>::const_iterator it = mesh.polygonVertexIndices.begin(); it != mesh.polygonVertexIndices.end(); ++it) {
    //     cout << *it << Qt::endl;
    // }
}





