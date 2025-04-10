#include <QtCore>
#include "objmesh.h"
#include "objmeshtest.h"
using namespace  ObjReader;


QTextStream cout(stdout, QIODevice::WriteOnly);

int main(int argc, char** argv)
{
    Q_UNUSED(argc)
    Q_UNUSED(argv)

    QString testcase("v 1 1 p\nvt 1 3"), message;
    QTextStream stream(&testcase);
    ObjMesh mesh;
    bool f = read(stream, mesh, message);

    cout << f << " " << message << " " <<Qt::endl;
}




