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
    void testParsePolygonBeforeVertex();
    void testReadTextStream();
    void testReadTextStreamWithGroup();
    void testPolygonParsing();
    void testTexturedPolygonParsing();
    void testPolygonWithNormalParsing();
    void testTexturedPolygonWithNormalParsing();
    void testVertexOutOfRange();
    void testFileParseFromRapidCube();
    void testFileParseFromRapidCube_mtl();
    void testFileParseFromRapidPrimitives();
    void testFileParseFromRapidMario();
    void testFileParseFromWikiIlligalSpaces();
    void testFileParseFromWikiInfNan();
};

}
#endif // OBJMESHTEST_H
