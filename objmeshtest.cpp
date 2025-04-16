#include "objmeshtest.h"
#include "objmesh.h"
#include "objmeshtools.h"
using namespace ObjReaderTest;
using namespace ObjReader;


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

void ObjMeshTest::testParseToken_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<bool>("isOkResult");

    QTest::newRow("correct") << "vt 0 0 0" << true;
    QTest::newRow("incorrect") << "br 0 0 0" << false;
    QTest::newRow("NotImplemented") << "vn 0 0 0" << true;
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
    QCOMPARE(mesh.polygonGroupNames.size(), groupsCount);
}

void ObjMeshTest::testPolygonParsing()
{
    QString message;
    QFETCH(QString, line);
    QFETCH(bool, isTextureUse);
    QFETCH(bool, isOkResult);
    QFETCH(QVector<int>, resultV);
    QFETCH(QVector<int>, resultT);

    QVector<int> vertexIndices;
    QVector<int> textureIndices;
    const QStringList lineList = line.split(' ', Qt::SkipEmptyParts);

    bool isOk = parsePolygon(lineList, vertexIndices, textureIndices, isTextureUse, message);

    if(isOkResult && !message.isEmpty())
        qDebug() << message;
    if (isOkResult && isOk) {
        QCOMPARE(vertexIndices, resultV);
        QCOMPARE(textureIndices, resultT);
    } else
        QCOMPARE(isOk, isOkResult);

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
    bool isOkMessage = message.contains("index out of range", Qt::CaseInsensitive);
    if(isOk)
        qDebug() << message;
    QVERIFY(isOkMessage);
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
    bool isOkMessage = message.contains("/0/0", Qt::CaseInsensitive);
    if(isOk)
        qDebug() << message;
    QVERIFY(isOkMessage);
}

void ObjMeshTest::testFileParseFromWikiInfNan()
{
    QString message;
    ObjReader::ObjMesh mesh;

    QString filename = QFINDTESTDATA("/data/ObjTorture/wikipedia/inf_nan.obj");
    bool isOk = ObjReader::read(filename, mesh, message);
    bool isOkMessage = message.contains("invalid parametrs inf", Qt::CaseInsensitive);
    if(isOk)
        qDebug() << message;
    QVERIFY(isOkMessage);
}

void ObjMeshTest::testParseVertex_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<bool>("isOkResult");
    QTest::addColumn<QVector3D>("result");

    QTest::newRow("long-mantissa") << "v 1.99999999999999999999999 1.1 1.2" << true << QVector3D(2, 1.1, 1.2);
    QTest::newRow("inf") << "v 1 inf 1.2" << false << QVector3D();
    QTest::newRow("-inf") << "v 1 -inf 1.2" << false << QVector3D();
    QTest::newRow("nan") << "v 1 1.1 nan" << false << QVector3D();
    QTest::newRow("string") << "v 1 err .5" << false << QVector3D();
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
    if(isOkResult && !message.isEmpty())
        qDebug() << message;
    if(isOkResult && isOk)
        QCOMPARE(vertex, result);
    else
        QCOMPARE(isOk, isOkResult);

}

void ObjMeshTest::testParseTexture_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<bool>("isOkResult");
    QTest::addColumn<QVector2D>("result");

    QTest::newRow("long-mantissa") << "vt 1.99999999999999999999999 1.1" << true << QVector2D(2, 1.1);
    QTest::newRow("inf") << "vt 1 inf 1.2" << false << QVector2D();
    QTest::newRow("-inf") << "vt 1 -inf 1.2" << false << QVector2D();
    QTest::newRow("nan") << "vt 1 nan" << false << QVector2D();
    QTest::newRow("string") << "vt 1 err" << false << QVector2D();
    QTest::newRow("normal") << "vt 1 1.1 .5" << true << QVector2D(1, 1.1);
}

void ObjMeshTest::testParseTexture()
{
    QString message;
    QVector2D coord;
    QFETCH(QString, line);
    QFETCH(bool, isOkResult);
    QFETCH(QVector2D, result);
    const QStringList lineList = line.split(' ', Qt::SkipEmptyParts);

    bool isOk = parseTextureFromLineBody(lineList, coord, message);
    if(isOkResult && !message.isEmpty())
        qDebug() << message;
    if(isOkResult && isOk)
        QCOMPARE(coord, result);
    else
        QCOMPARE(isOk, isOkResult);
}

void ObjMeshTest::testPolygonParsing_data()
{
    QTest::addColumn<QString>("line");
    QTest::addColumn<bool>("isTextureUse");
    QTest::addColumn<bool>("isOkResult");
    QTest::addColumn<QVector<int>>("resultV");
    QTest::addColumn<QVector<int>>("resultT");

    QTest::newRow("float") << "f 1.99999999999999999999999 0 0" << false << false << QVector<int>() << QVector<int>();
    QTest::newRow("correct") << "f 1 1 1" << false << true << QVector<int>{0, 0, 0} << QVector<int>();
    QTest::newRow("hasUv") << "f 1 1 1" << true << false << QVector<int>() << QVector<int>();
    QTest::newRow("has-not-Uv") << "f 1/1 1/1 1/1" << false << false << QVector<int>() << QVector<int>();
    QTest::newRow("normal-has-Uv") << "f 1/2/1 2/3/1 3/4/1" << true << true << QVector<int>{0,1,2} << QVector<int>{1,2,3};
    QTest::newRow("normal-has-not-Uv") << "f 1//1 2//1 3//1" << false << true << QVector<int>{0,1,2} << QVector<int>();
}



void ObjMeshTest::testParseToken()
{
    QString message;
    ObjToken token;
    QFETCH(QString, line);
    QFETCH(bool, isOkResult);

    const QStringList lineList = line.split(' ', Qt::SkipEmptyParts);

    bool isOk = parseTokenFromLine(lineList, token, message);
    if(isOkResult && !message.isEmpty())
        qDebug() << message;
    else
        QCOMPARE(isOk, isOkResult);
}


