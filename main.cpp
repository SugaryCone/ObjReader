#include <QtCore>
#include <QDebug>
#include <QTest>
#include "objmeshtools.h"
#include "objmeshtest.h"
#include "viewport/viewport.h"
#include "viewport/mainwindow.h"

QTextStream cout(stdout, QIODevice::WriteOnly);

int main(int argc, char** argv)
{
    ObjReaderTest::ObjMeshTest tests;
    int exitCode = QTest::qExec(&tests);

    QApplication a(argc, argv);
    MainWindow window;
    window.show();
    //window.loadMesh();
    exitCode += a.exec();

    return exitCode;
}





