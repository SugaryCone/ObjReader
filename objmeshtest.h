#ifndef OBJMESHTEST_H
#define OBJMESHTEST_H
#include <QtTest>

namespace ObjReaderTest
{

class ObjMeshTest: public QObject
{
    Q_OBJECT
private slots:
    void testParseUnexpectedToken();
};

}
#endif // OBJMESHTEST_H
