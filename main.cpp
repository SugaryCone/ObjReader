// module or class includes
#include <QtCore>
#include "objmesh.h"
// text stream is text-codec aware
QTextStream cout(stdout, QIODevice::WriteOnly);

int main(int argc, char** argv)
{
    Q_UNUSED(argc)
    Q_UNUSED(argv)

    QString testcase("v 1 1 3\nvt 1 3 2 3"), message;
    QTextStream stream(&testcase);
    ObjMesh mesh;
    bool f = ObjMesh::read(stream, mesh, message);

    cout << f << " " << message << " " <<Qt::endl;
}
