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
    void testParseIncorrectVertex();
    void testParseCorrectTexture();
    void testParseIncorrectTexture();
    void testParsePolygonBeforeVertex();
    void testReadTextStream();


    void testFileParseWithGroup();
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

    void testParseVertex_data();
    void testParseVertex();
};

}
#endif // OBJMESHTEST_H
