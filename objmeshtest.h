#ifndef OBJMESHTEST_H
#define OBJMESHTEST_H
#include <QtTest>

namespace ObjReaderTest
{

class ObjMeshTest: public QObject
{
    Q_OBJECT
private slots:
    void testParsePolygonBeforeVertex();
    void testReadTextStream_data();
    void testReadTextStream();

    void testParseToken_data();
    void testParseToken();

    void testParseVertex_data();
    void testParseVertex();

    void testParseTexture_data();
    void testParseTexture();

    void testPolygonParsing_data();
    void testPolygonParsing();
    void testVertexOutOfRange();

    void testFileParseWithGroup();
    void testFileParseWithAlternateGroup();
    void testFileParseFromRapidCube();
    void testFileParseFromRapidCube_mtl();
    void testFileParseFromRapidPrimitives();
    void testFileParseFromRapidMario();
    void testFileParseFromWikiIlligalSpaces();
    void testFileParseFromWikiInfNan();

    // void testPackTriangleVertexCoordsToFlat_data();
    // void testPackTriangleVertexCoordsToFlat();

};

}
#endif // OBJMESHTEST_H
