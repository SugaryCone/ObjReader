#ifndef OBJMESHTEST_H
#define OBJMESHTEST_H
#include <QtTest>

namespace ObjReaderTest
{

class ObjMeshTest: public QObject
{
    Q_OBJECT
private slots:
    void testParseToken();
    void testParseUnexpectedToken();
    void testParseCorrectVertex();
    void testParseIncorrectVertex();
    void testParseCorrectTexture();
    void testParseIncorrectTexture();
    void testReadTextStream();
};

}
#endif // OBJMESHTEST_H
