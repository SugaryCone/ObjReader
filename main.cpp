#include <QtCore>
#include <QDebug>
#include <QTest>
#include "objmeshtools.h"
#include "objmeshtest.h"


QTextStream cout(stdout, QIODevice::WriteOnly);

int main(int argc, char** argv)
{
    Q_UNUSED(argc)
    Q_UNUSED(argv)

    ObjReaderTest::ObjMeshTest tests;
    int exitCode = QTest::qExec(&tests);

    return exitCode;
}





