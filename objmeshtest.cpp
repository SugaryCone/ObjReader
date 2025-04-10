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
    QCOMPARE(isOk, true);
}
