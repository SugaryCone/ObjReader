#include "objmeshtest.h"
#include "objmesh.h"
using namespace ObjReaderTest;
using namespace ObjReader;

void ObjMeshTest::testParseUnexpectedToken()
{
    QString message;
    ObjToken token;

    QStringList lineList = {"qwe", "1.1", "1.2", "0.1"};
    bool isOk = parseTokenFromLine(lineList, token, message);
    QVERIFY(!isOk);
    QCOMPARE(token, ObjToken::Unknown);

    lineList[0] = " ";
    isOk = parseTokenFromLine(lineList, token, message);
    QVERIFY(!isOk);
    QCOMPARE(token, ObjToken::Unknown);
}

void ObjMeshTest::testParseCorrectVertex()
{
    QString message;
    QVector3D vertex;
    QVector3D rightVertex = {1.1f, 1.2f, 0.1f};
    QStringList lineList = {"v", "1.1", "1.2", "0.1"};

    bool isOk = parseVertexFromLineBody(lineList, vertex, message);
    QVERIFY(isOk);
    QCOMPARE(vertex, rightVertex);
    // lineList[0] = " ";
    // isOk = parseTokenFromLine(lineList, token, message);
    // QVERIFY(!isOk);
    // QCOMPARE(token, ObjToken::Unknown);
}

void ObjMeshTest::testParseIncorrectVertex()
{
    QString message;
    QVector3D vertex;
    bool isOk;
    QStringList lineList = {"v", "1.1", ";", "0.1"};
    isOk = parseVertexFromLineBody(lineList, vertex, message);
    QVERIFY(!isOk);

    lineList[1] = "@";
    isOk = parseVertexFromLineBody(lineList, vertex, message);
    QVERIFY(!isOk);
}

void ObjMeshTest::testParseCorrectTexture()
{
    QString message;
    QVector2D coord;
    QVector2D rightCoord = {1.1f, 1.2f};
    QStringList lineList = {"vt", "1.1", "1.2", "0.1"};

    bool isOk = parseTextureFromLineBody(lineList, coord, message);
    QVERIFY(isOk);
    QCOMPARE(coord, rightCoord);
}

void ObjMeshTest::testParseIncorrectTexture()
{
    QString message;
    QVector2D coord;
    bool isOk;
    QStringList lineList = {"vt", "1.1", ";", "0.1"};
    isOk = parseTextureFromLineBody(lineList, coord, message);
    QVERIFY(!isOk);

    lineList[1] = "@";
    isOk = parseTextureFromLineBody(lineList, coord, message);
    QVERIFY(!isOk);
}

void ObjMeshTest::testReadTextStream()
{
    QString testcase("v 1 1 1\nvt 1 3");
    QString message;
    QTextStream stream(&testcase);
    ObjReader::ObjMesh mesh;
    bool isOk = read(stream, mesh, message);
    QVERIFY(isOk);


    testcase = "v 1 1 1\nvt 1 3 1";
    stream.setString(&testcase);
    isOk = read(stream, mesh, message);
    QVERIFY(isOk);


    testcase = "v 1 1 s\nvt 1 3";
    stream.setString(&testcase);
    isOk = read(stream, mesh, message);
    QVERIFY(!isOk);


    testcase = "v 1 1 1 1\nvt 1 3 1 1";
    stream.setString(&testcase);
    isOk = read(stream, mesh, message);
    QVERIFY(isOk);


    testcase = "v 1 1 1 1\nvt 1 3 1 1\n# test comm";
    stream.setString(&testcase);
    isOk = read(stream, mesh, message);
    QVERIFY(isOk);
}

void ObjMeshTest::testParseToken()
{
    QString message;
    ObjToken token;

    QStringList lineList = {"v", "1.1", "1.2", "0.1"};
    bool isOk = parseTokenFromLine(lineList, token, message);
    QVERIFY(isOk);
    QCOMPARE(token, ObjToken::Vertex);

    lineList[0] = "vt";
    isOk = parseTokenFromLine(lineList, token, message);
    QVERIFY(isOk);
    QCOMPARE(token, ObjToken::Texture);
}


