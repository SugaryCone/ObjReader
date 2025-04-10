#include <QtCore>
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

    QString testcase("v 1 1 p\nvt 1 3");
    QString message;
    QTextStream stream(&testcase);
    ObjReader::ObjMesh mesh;
    bool f = ObjReader::read(stream, mesh, message);

    cout << f << " " << message << " " <<Qt::endl;
}




