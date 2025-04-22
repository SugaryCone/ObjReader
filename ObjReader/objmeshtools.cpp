#include "objmeshtools.h"
namespace  ObjReader {

ObjMesh read(const QString &filename, QString &message)
{
    QString errMessage;
    QFile objFile(filename);
    if(!openfileOrAppendErrorMessage(objFile, errMessage)){
        message = errMessage;
    }

    QTextStream objStream(&objFile);
    ObjMesh result = read(objStream, errMessage);

    if(!errMessage.isEmpty()) {
        message = errMessage;
    }
    return result;
}

bool openfileOrAppendErrorMessage(QFile &file, QString &message)
{
    if (file.open(QIODevice::ReadOnly))
        return true;

    message += " File doesn't open";
    return false;
}

ObjMesh read(QTextStream &stream, QString &message)
{
    //! REVIEW: отдельно поля, а потом отдавать в конструктор
    QVector<QVector3D> geometricVertices;
    QVector<QVector2D> textureVertices;
    QVector<int> polygonVertexIndices;
    QVector<int> polygonTextureVertexIndices;
    QVector<int> startPolygonVertexIndices;
    QVector<int> polygonGroupIndex;
    QVector<QString> polygonGroupNames;

    int currentGroupIndex = -1;
    int lineCounter = 0;
    while(!stream.atEnd()){
        ObjToken token;
        ++lineCounter;
        const QString line = stream.readLine();
        const QStringList lineList = line.split(' ', Qt::SkipEmptyParts);
        if(lineList.isEmpty())
            continue;
        if(!parseTokenFromLine(lineList, token, message)) {
            message += " line: " + QString::number(lineCounter);
            break;
        }
        if(token == ObjToken::Comment)
            continue;
        else if(token == ObjToken::Vertex) {
            QVector3D vertex;
            if(!parseVertexFromLineBody(lineList, vertex, message)){
                message += " line: " + QString::number(lineCounter);
                break;
            }
            geometricVertices.append(vertex);
        } else if(token == ObjToken::Texture) {
            QVector2D coord;
            if(!parseTextureFromLineBody(lineList, coord, message)){
                message += " line: " + QString::number(lineCounter);
                break;
            }
            textureVertices.append(coord);
        } else if(token == ObjToken::Group) {
            QString newGroupName;
            if (!parseGroupName(lineList, newGroupName, message)) {
                message += QString("parse groupName error line: %1").arg(lineCounter);
                break;
            }
            if (newGroupName.isEmpty()) {
                continue;
            }
            int newGroupIndex = polygonGroupNames.indexOf(newGroupName);
            if(newGroupIndex == -1){
                polygonGroupNames.append(newGroupName);
                newGroupIndex = polygonGroupNames.size()-1;
            }
            currentGroupIndex = newGroupIndex;

        } else if(token == ObjToken::Face) {
            QVector<int> vertexIndices;
            QVector<int> textureIndices;
            if(!parsePolygon(lineList, vertexIndices, textureIndices, !textureVertices.empty(), message)) {
                message += " line: " + QString::number(lineCounter);
                break;
            }
            if (!checkIndicesInRange(vertexIndices, geometricVertices.size(), message)) {
                message += QString("line: %1").arg(lineCounter);
                break;
            }
            if (!checkIndicesInRange(textureIndices, textureVertices.size(), message)) {
                message += QString("line: %1").arg(lineCounter);
                break;
            }
            startPolygonVertexIndices.append(polygonVertexIndices.size());
            polygonVertexIndices.append(vertexIndices);
            polygonTextureVertexIndices.append(textureIndices);
            polygonGroupIndex.append(currentGroupIndex);
        }
    }
    startPolygonVertexIndices.append(polygonVertexIndices.size());
    if(!textureVertices.empty() && polygonVertexIndices.size() != polygonTextureVertexIndices.size()){
        message += " mesh has UV, but not used everywhere";
    }
    ObjMesh mesh = ObjMesh(
        geometricVertices,
        textureVertices,
        polygonVertexIndices,
        polygonTextureVertexIndices,
        startPolygonVertexIndices,
        polygonGroupIndex,
        polygonGroupNames);
    return mesh;
}

bool checkIndicesInRange(const QVector<int> &indices, int range, QString &message)
{
    for (QVector<int>::const_iterator it = indices.begin(); it != indices.end(); ++it) {
        if(*it < 0 || *it >= range){
            message += QString("index %1 out of range (0;%2] ").arg(*it+1).arg(range);
            return false;
        }
    }
    return true;
}

bool parseTokenFromLine(const QStringList &lineList, ObjToken &token, QString &message)
{
    Q_ASSERT(!lineList.empty());
    const QString head = lineList[0];
    if(head == "v")
        token = ObjToken::Vertex;
    else if(head == "vt")
        token = ObjToken::Texture;
    else if(head == "f")
        token = ObjToken::Face;
    else if(head == "g")
        token = ObjToken::Group;
    else if(head[0] == "#")
        token = ObjToken::Comment;
    else if(notImplementedTokens.contains(head))
        token = ObjToken::NotImplemented;
    else {
        message += QString("Unexpected token %1").arg(head);
        token = ObjToken::Unknown;
        return false;
    }
    return true;
}

bool parseVertexFromLineBody(const QStringList &lineList, QVector3D &vertex, QString &message)
{
    Q_ASSERT(!lineList.empty());
    if(lineList.size() < 4) {
        message += QString("Not enough parametrs %1").arg(lineList.size());
        return false;
    }
    for (int blockIndex = 0; blockIndex < 3; ++blockIndex) {
        bool parseFlag = false;
        float param = lineList[blockIndex + 1].toFloat(&parseFlag);
        if(parseFlag && (param == param && !std::isinf(param)))
            vertex[blockIndex] = param;
        else {
            message += QString("not a float %1").arg(lineList[blockIndex + 1]);
            return false;
        }
    }
    return true;
}

bool parseTextureFromLineBody(const QStringList &lineList, QVector2D &coord, QString &message)
{
    Q_ASSERT(!lineList.empty());
    if (lineList.size() < 3) {
        message += QString("Not enough parametrs %1").arg(lineList.size());
        return false;
    }
    for (int blockIndex = 0; blockIndex < 2; ++blockIndex){
        bool parseFlag = false;
        float param = lineList[blockIndex+1].toFloat(&parseFlag);
        if(parseFlag && (param == param && !std::isinf(param)))
            coord[blockIndex] = param;
        else {
            message += QString("not a float %1").arg(lineList[blockIndex+1]);
            return false;
        }
    }
    return true;
}

bool parsePolygon(const QStringList &lineList, QVector<int> &VertexIndices, QVector<int> &TextureIndices, bool isTextureUse, QString &message)
{
    Q_ASSERT(!lineList.empty());
    QVector<int> tempVertexIndices;
    QVector<int> tempTextureIndices;
    bool parseVertexFlag = false;
    bool parseTextureFlag = false;

    if (lineList.size() < 4) {
        message += QString("Not enough parametrs %1").arg(lineList.size());
        return false;
    }
    for (int blockIndex = 0; blockIndex < lineList.size() - 1; ++blockIndex) {
        QString blockString = lineList[blockIndex+1];
        QStringList blockParams = blockString.split('/');
        if (blockParams.size() == 1) {
            if(isTextureUse){
                message += QString("Not enough parametrs in block %1").arg(blockString);
                return false;
            }
            int paramVertex = blockString.toInt(&parseVertexFlag);
            if(!parseVertexFlag) {
                message += QString("parse int error in block(has no UV) %1 ").arg(lineList[blockIndex+1]);
                return false;
            }
            tempVertexIndices.append(paramVertex - 1);

        } else if (blockParams.size() >= 2) {
            int paramVertex = blockParams[0].toInt(&parseVertexFlag);
            int paramTexture = blockParams[1].toInt(&parseTextureFlag);
            // parseVertexFlag = parseVertexFlag && (paramVertex != NAN && paramVertex != INFINITY);
            // parseTextureFlag = parseTextureFlag && (paramTexture != NAN && paramTexture != INFINITY);

            if (blockParams.size() == 2 && parseVertexFlag && !isTextureUse) {
                message += QString("use UV, but undeclared UV coords %1").arg(blockString);
                return false;
            }

            if (parseVertexFlag && parseTextureFlag && isTextureUse) {
                tempVertexIndices.append(paramVertex - 1);
                tempTextureIndices.append(paramTexture - 1);

            } else if (parseVertexFlag && !isTextureUse) {
                tempVertexIndices.append(paramVertex - 1);
            } else {
                message += QString("parse int error in block %1 ").arg(blockString);
                return false;
            }
        }
    }
    VertexIndices = tempVertexIndices;
    TextureIndices = tempTextureIndices;
    return true;
}

bool parseGroupName(const QStringList &lineList, QString &groupName, QString &message)
{
    Q_ASSERT(!lineList.empty());
    if (lineList.size() > 2) {
        message += QString("Not enough parametrs %1").arg(lineList.size());
        return false;
    }
    if (lineList.size() == 1) {
        groupName = "";
        return true;
    }
    groupName = lineList[1];
    return true;
}

QVector<int> buildTriangleVertexIndices(const QVector<int> &polygonVertexIndices, const QVector<int> &polygonStart)
{
    QVector<int> triangles;

    for (int i = 0; i < polygonStart.size()-1; ++i) {
        int startIndex = polygonStart[i];
        int endIndex = polygonStart[i + 1];

        if (endIndex - startIndex < 3) {
            continue;
        }
        int fanVertex = polygonVertexIndices[startIndex];
        for (int j = startIndex + 1; j < endIndex - 1; ++j) {
            triangles.append(fanVertex);
            triangles.append(polygonVertexIndices[j]);
            triangles.append(polygonVertexIndices[j + 1]);
        }
    }
    return triangles;
}

QVector<float> packTriangleVertexCoordsToFlat(const QVector<QVector3D> &vertices, const QVector<int> &polygonVertexIndices)
{
    QVector<float> triangleVertexCoords;
    triangleVertexCoords.reserve(polygonVertexIndices.size()*3);

    for (auto it = polygonVertexIndices.begin(); it != polygonVertexIndices.end(); ++it) {
        int index = *it;
        QVector3D vertex = vertices[index];
        triangleVertexCoords.append(vertex.x());
        triangleVertexCoords.append(vertex.y());
        triangleVertexCoords.append(vertex.z());
    }
    return triangleVertexCoords;
}

QVector<float> buildTriangleNormalOfFlatTriangleVertices(const QVector<QVector3D> &vertices, const QVector<int> &polygonTriangleVertexIndices)
{
    QVector<float> triangleNormalCoords;
    triangleNormalCoords.reserve(polygonTriangleVertexIndices.size());
    for (int polygonIndex = 0; polygonIndex < polygonTriangleVertexIndices.size(); polygonIndex += 3) {
        QVector3D a = vertices[polygonTriangleVertexIndices[polygonIndex]];
        QVector3D b = vertices[polygonTriangleVertexIndices[polygonIndex+1]];
        QVector3D c = vertices[polygonTriangleVertexIndices[polygonIndex+2]];
        QVector3D normal = QVector3D::normal(a,b,c).normalized();

        for(int i = 0; i < 3; ++i){
            triangleNormalCoords.append(normal.x());
            triangleNormalCoords.append(normal.y());
            triangleNormalCoords.append(normal.z());
        }
    }
    return triangleNormalCoords;
}

}
