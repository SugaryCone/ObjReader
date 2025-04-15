#include "objmesh.h"

namespace ObjReader {

bool read(QString filename, ObjMesh &mesh, QString &message)
{
    QString errMessage = "Error:";
    QFile objFile(filename);
    if(openfile(objFile, errMessage)){
        QTextStream objStream(&objFile);
        bool isReadOk = read(objStream, mesh, errMessage);
        objFile.close();
        if(!isReadOk) {
            message = errMessage;
            return false;
        }
        return true;
    }
    message = errMessage;
    return false;
}

bool openfile(QFile &file, QString &message)
{
    if(file.open(QIODevice::ReadOnly)){
        return true;
    }
    message += " File doesn't open";
    return false;
}

bool read(QTextStream &stream, ObjMesh &mesh, QString &message)
{
    ObjMesh tempMesh;
    tempMesh.startGroupPolygonIndices.append(QPair<QString, int>(tempMesh.defaultGroupName, 0));
    int lineCounter = 0;
    while(!stream.atEnd()){
        ObjToken token;
        ++lineCounter;
        QString line = stream.readLine();
        QStringList lineList = line.split(' ', Qt::SkipEmptyParts);
        if(lineList.isEmpty())
            continue;
        if(!parseTokenFromLine(lineList, token, message)) {
            message += " line: " + QString::number(lineCounter);
            return false;
        }
        if(token == ObjToken::Comment)
            continue;
        else if(token == ObjToken::Vertex) {
            QVector3D vertex;
            if(!parseVertexFromLineBody(lineList, vertex, message)){
                message += " line: " + QString::number(lineCounter);
                return false;
            }
            tempMesh.geometricVertices.append(vertex);
        }
        else if(token == ObjToken::Texture) {
            QVector2D coord;
            if(!parseTextureFromLineBody(lineList, coord, message)){
                message += " line: " + QString::number(lineCounter);
                return false;
            }
            tempMesh.textureCoords.append(coord);
            tempMesh.isTextureUse = true;
        }
        else if(token == ObjToken::Group) {
            QString newGroupName;
            if (!parseGroupName(lineList, newGroupName, message)) {
                message += QString("parse groupName error line: %1").arg(lineCounter);
                return false;
            }
            if (newGroupName.isEmpty()) {
                continue;
            }
            tempMesh.startGroupPolygonIndices.append(QPair<QString, int>(newGroupName, tempMesh.startPolygonVertexIndices.size()));
        }
        else if(token == ObjToken::Face) {
            if(tempMesh.isTextureUse){
                QVector<int> VertexIndices;
                QVector<int> TextureIndices;
                if(!parseTexturedPolygon(lineList, VertexIndices, TextureIndices, message)) {
                    message += " line: " + QString::number(lineCounter);
                    return false;
                }
                if (!checkIndicesInRange(VertexIndices, tempMesh.geometricVertices.size())) {
                    message += QString("vertex index out of range line: %1").arg(lineCounter);
                    return false;
                }
                qDebug() << tempMesh.polygonTextureIndices.size();
                if (!checkIndicesInRange(TextureIndices, tempMesh.textureCoords.size())) {
                    message += QString("texture index out of range line: %1").arg(lineCounter);
                    return false;
                }
                tempMesh.startPolygonVertexIndices.append(tempMesh.polygonVertexIndices.size());
                //tempMesh.startPolygonTextureIndices.append(tempMesh.polygonTextureIndices.size());
                tempMesh.polygonVertexIndices.append(VertexIndices);
                tempMesh.polygonTextureIndices.append(TextureIndices);
            } else {
                QVector<int> VertexIndices;
                if(!parsePolygon(lineList, VertexIndices, message)){
                    message += " line: " + QString::number(lineCounter);
                    return false;
                }
                if (!checkIndicesInRange(VertexIndices, tempMesh.geometricVertices.size())) {
                    message += QString("vertex index out of range line: %1").arg(lineCounter);
                    return false;
                }
                tempMesh.startPolygonVertexIndices.append(tempMesh.polygonVertexIndices.size());
                tempMesh.polygonVertexIndices.append(VertexIndices);
            }
        }
    }
    tempMesh.startGroupPolygonIndices.append(QPair<QString, int>("end", tempMesh.startPolygonVertexIndices.size()));
    tempMesh.startPolygonVertexIndices.append(tempMesh.polygonVertexIndices.size());
    //tempMesh.startPolygonTextureIndices.append(tempMesh.polygonTextureIndices.size());
    mesh = tempMesh;
    return true;
}

bool checkIndicesInRange(const QVector<int> &indices, int range) {
    for (QVector<int>::const_iterator it = indices.begin(); it != indices.end(); ++it) {
        if(*it < 0 || *it >= range){
            return false;
        }
    }
    return true;
}

bool parseTokenFromLine(const QStringList &lineList, ObjToken &token, QString &message)
{
    QString head = lineList[0];
    if(head == "v")
        token = ObjToken::Vertex;
    else if(head == "vt")
        token = ObjToken::Texture;
    else if(head == "f")
        token = ObjToken::Face;
    else if(head == "g")
        token = ObjToken::Group;
    else if(head == "#")
        token = ObjToken::Comment;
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
        if(parseFlag)
            vertex[blockIndex] = param;
        else {
            message += QString("invalid parametrs %1").arg(lineList[blockIndex+1]);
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
        if(parseFlag)
            coord[blockIndex] = param;
        else {
            message += QString("invalid parametrs %1").arg(lineList[blockIndex+1]);
            return false;
        }
    }
    return true;
}

bool parseTexturedPolygon(const QStringList &lineList, QVector<int> &VertexIndices, QVector<int> &TextureIndices, QString &message )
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
    for(int blockIndex = 0; blockIndex < lineList.size() - 1; ++blockIndex) {
        QString blockString = lineList[blockIndex+1];
        QStringList blockParams = blockString.split('/', Qt::SkipEmptyParts);
        if(blockParams.size() < 2){
            message += QString("Not enough parametrs in block %1").arg(blockString);
            return false;
        }
        int paramVertex = blockParams[0].toInt(&parseVertexFlag);
        int paramTexture = blockParams[1].toInt(&parseTextureFlag);
        if (parseVertexFlag && parseTextureFlag) {
            tempVertexIndices.append(paramVertex - 1);
            tempTextureIndices.append(paramTexture - 1);
        } else {
            message += QString("invalid parametrs in block %1").arg(blockString);
            return false;
        }

    }
    VertexIndices = tempVertexIndices;
    TextureIndices = tempTextureIndices;
    return true;
}

bool parsePolygon(const QStringList &lineList, QVector<int> &VertexIndices, QString &message)
{
    Q_ASSERT(!lineList.empty());
    QVector<int> tempVertexIndices;
    bool parseVertexFlag = false;
    if (lineList.size() < 4) {
        message += QString("Not enough parametrs %1").arg(lineList.size());
        return false;
    }
    for (int blockIndex = 0; blockIndex < lineList.size() - 1; ++blockIndex) {
        int paramVertex = lineList[blockIndex + 1].toInt(&parseVertexFlag);
        if(!parseVertexFlag) {
            if(lineList[blockIndex + 1].split('/').size() == 2)
                message += QString("no textured coords %1").arg(lineList[blockIndex+1]);
            else
                message += QString("invalid parametrs in block %1").arg(lineList[blockIndex+1]);
            return false;
        }
        tempVertexIndices.append(paramVertex - 1);
    }
    VertexIndices = tempVertexIndices;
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

}
