#include <QtCore>
#include <QDebug>
#include <QTest>
#include <ObjReader/objmeshtools.h>
#include <ObjMeshTest/objmeshtest.h>
#include "Viewport/viewport.h"
#include "mainwindow.h"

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





