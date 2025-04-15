#include "objmeshtest.h"
#include "objmesh.h"
#include "objmeshtools.h"
using namespace ObjReaderTest;
using namespace ObjReader;

void ObjMeshTest::testParseUnexpectedToken()
{
    QString message;
    ObjToken token;

    QStringList lineList = {"UnexpectedToken", "1.1", "1.2", "0.1"};
    bool isOk = parseTokenFromLine(lineList, token, message);
    QVERIFY(!isOk);
    QCOMPARE(token, ObjToken::Unknown);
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

void ObjMeshTest::testParsePolygonBeforeVertex()
{
    QString testcase(R"(
f 1 2 3
v 0 0 0
v 0 0 0
v 0 0 0
)");
    QString message;
    QTextStream stream(&testcase);
    ObjReader::ObjMesh mesh;
    bool isOk = read(stream, mesh, message);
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

void ObjMeshTest::testFileParseWithGroup()
{
    QString message;
    ObjReader::ObjMesh mesh;
    int groupsCount = 6;
    QString filename = QFINDTESTDATA("/data/ObjTorture/cube_groups.obj");

    bool isOk = ObjReader::read(filename, mesh, message);
    if(!isOk)
        qDebug() << message;
    QVERIFY(isOk);
    QCOMPARE(mesh.polygonGroupNames.size(),groupsCount);
}

void ObjMeshTest::testPolygonParsing()
{
    QString message;
    QStringList lineList = {"f", "1", "2", "3", "4"};
    QVector<int> right = {0,1,2,3};
    QVector<int> vertexIndices;
    QVector<int> textureIndices;
    bool isTextureUse = false;
    bool isOk = parsePolygon(lineList, vertexIndices, textureIndices, isTextureUse, message);

    QVERIFY(isOk);
    QCOMPARE(vertexIndices, right);
}

void ObjMeshTest::testTexturedPolygonParsing()
{
    QString message;
    QStringList lineList = {"f", "1/2", "2/3", "3/4", "4/5"};
    QVector<int> rightV = {0,1,2,3};
    QVector<int> rightT = {1,2,3,4};
    QVector<int> vertexIndices;
    QVector<int> textureIndices;
    bool isTextureUse = true;
    bool isOk = parsePolygon(lineList, vertexIndices, textureIndices, isTextureUse, message);

    QVERIFY(isOk);
    QCOMPARE(vertexIndices, rightV);
    QCOMPARE(textureIndices, rightT);
}

void ObjMeshTest::testPolygonWithNormalParsing()
{
    QString message;
    QStringList lineList = {"f", "1//2", "2//3", "3//4", "4//5"};
    QVector<int> rightV = {0,1,2,3};
    //QVector<int> rightT = {1,2,3,4};
    QVector<int> vertexIndices;
    QVector<int> textureIndices;
    bool isTextureUse = false;
    bool isOk = parsePolygon(lineList, vertexIndices, textureIndices, isTextureUse, message);

    QVERIFY(isOk);
    QCOMPARE(vertexIndices, rightV);
    //QCOMPARE(textureIndices, rightT);
}

void ObjMeshTest::testTexturedPolygonWithNormalParsing()
{
    QString message;
    QStringList lineList = {"f", "1/2/3", "2/3/4", "3/4/5", "4/5/6"};
    QVector<int> rightV = {0,1,2,3};
    QVector<int> rightT = {1,2,3,4};
    QVector<int> vertexIndices;
    QVector<int> textureIndices;
    bool isTextureUse = true;
    bool isOk = parsePolygon(lineList, vertexIndices, textureIndices, isTextureUse, message);

    QVERIFY(isOk);
    QCOMPARE(vertexIndices, rightV);
    QCOMPARE(textureIndices, rightT);
}

void ObjMeshTest::testVertexOutOfRange()
{
    QString message;
    int range = 10;
    QVector<int> vertexIndices = {0,1,2,3};
    QVector<int> textureIndices = {1,10,3,4};
    bool isOk = checkIndicesInRange(vertexIndices, range);
    QVERIFY(isOk);

    isOk = checkIndicesInRange(textureIndices, range);
    QVERIFY(!isOk);

}

void ObjMeshTest::testFileParseFromRapidCube()
{
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = QFINDTESTDATA("/data/ObjTorture/rapidobj/cube.obj");

    bool isOk = ObjReader::read(filename, mesh, message);
    if(!isOk)
        qDebug() << message;
    QVERIFY(isOk);
}

void ObjMeshTest::testFileParseFromRapidCube_mtl()
{
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = QFINDTESTDATA("/data/ObjTorture/rapidobj/cube_mtl.obj");
    bool isOk = ObjReader::read(filename, mesh, message);
    if(!isOk)
        qDebug() << message;
    QVERIFY(isOk);
}

void ObjMeshTest::testFileParseFromRapidPrimitives()
{
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = QFINDTESTDATA("/data/ObjTorture/rapidobj/primitives.obj");
    //не пройдет из-за отрицательных индексов
    bool isOk = ObjReader::read(filename, mesh, message);
    QVERIFY(!isOk);
}

void ObjMeshTest::testFileParseFromRapidMario()
{
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = QFINDTESTDATA("/data/ObjTorture/rapidobj/mario.obj");

    bool isOk = ObjReader::read(filename, mesh, message);
    if(!isOk)
        qDebug() << message;
    QVERIFY(isOk);
}

void ObjMeshTest::testFileParseFromWikiIlligalSpaces()
{
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = QFINDTESTDATA("/data/ObjTorture/wikipedia/illegal_face_spaces.obj");
    bool isOk = ObjReader::read(filename, mesh, message);
    // if(!isOk)
    //     qDebug() << message;
    QVERIFY(!isOk);
}

void ObjMeshTest::testFileParseFromWikiInfNan()
{
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = QFINDTESTDATA("/data/ObjTorture/wikipedia/inf_nan.obj");
    bool isOk = ObjReader::read(filename, mesh, message);
    if(!isOk)
        qDebug() << message;
    QVERIFY(!isOk);
}

void ObjMeshTest::testParseVertex_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<bool>("isOkResult");
    QTest::addColumn<QVector3D>("result");

    QTest::newRow("long-mantissa") << "v 1.99999999999999999999999 1.1 1.2" << true << QVector3D(2, 1.1, 1.2);
    QTest::newRow("inf") << "v 1 inf 1.2" << false << QVector3D();
    QTest::newRow("nan") << "v 1 1.1 nan" << false << QVector3D();
    QTest::newRow("normal") << "v 1 1.1 .5" << true << QVector3D(1, 1.1, 0.5);
}

void ObjMeshTest::testParseVertex()
{
    QString message;
    QVector3D vertex;
    QFETCH(QString, line);
    QFETCH(bool, isOkResult);
    QFETCH(QVector3D, result);
    const QStringList lineList = line.split(' ', Qt::SkipEmptyParts);

    bool isOk = parseVertexFromLineBody(lineList, vertex, message);
    if(!message.isEmpty())
        qDebug() << message;
    if(isOkResult && isOk)
        QCOMPARE(vertex, result);
    else
        QCOMPARE(isOk, isOkResult);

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


