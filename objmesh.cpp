#include "objmesh.h"

namespace ObjReader {

bool read(QString filename, ObjMesh &mesh, QString &message) {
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

bool read(QTextStream &stream, ObjMesh &mesh, QString &message) {
    int lineCounter = 0;
    while(!stream.atEnd()){
        ObjToken token;
        lineCounter++;
        QString line = stream.readLine();
        QStringList lineList = line.split(' ', Qt::SkipEmptyParts);
        if(lineList.isEmpty())
            continue;

        if(!parseTokenFromLine(lineList, token, message)) {
            message += " line: " + QString::number(lineCounter);
            return false;
        }

        if(token == ObjToken::Vertex) {
            QVector3D vertex;
            if(!parseVertexFromLineBody(lineList, vertex, message)){
                message += " line: " + QString::number(lineCounter);
                return false;
            }
            mesh.geometricVertices.append(vertex);
        }
        if(token == ObjToken::Texture) {
            QVector2D coord;
            if(!parseTextureFromLineBody(lineList, coord, message)){
                message += " line: " + QString::number(lineCounter);
                return false;
            }
            mesh.textureCoords.append(coord);
        }
    }
    return true;
}

bool parseTokenFromLine(const QStringList &lineList, ObjToken &token, QString &message){
    QString head = lineList[0];
    if(head == "v")
        token = ObjToken::Vertex;
    else if(head == "vt")
        token = ObjToken::Texture;
    else if(head == "f")
        token = ObjToken::Face;
    else if(head == "g")
        token = ObjToken::Group;
    else {
        message += QString("NUnexpected token %1").arg(head);
        token = ObjToken::Unknown;
        return false;
    }
    return true;
}

bool parseVertexFromLineBody(const QStringList &lineList, QVector3D &vertex, QString &message) {
    bool parseFlag = false;
    if(lineList.size() < 4) {
        message += QString("Not enough parametrs %1").arg(lineList.size());
        return false;
    }
    for(int i = 0; i < 3; i++){
        float param = lineList[i + 1].toFloat(&parseFlag);
        if(parseFlag)
            vertex[i] = param;
        else {
            message += QString("invalid parametrs %1").arg(lineList[i+1]);
            return false;
        }
    }
    return true;
}

bool parseTextureFromLineBody(const QStringList &lineList, QVector2D &coord, QString &message) {
    bool parseFlag = false;
    if(lineList.size() < 3) {
        message += QString("Not enough parametrs %1").arg(lineList.size());
        return false;
    }
    for(int i = 0; i < 2; i++){
        float param = lineList[i+1].toFloat(&parseFlag);
        if(parseFlag)
            coord[i] = param;
        else{
            message += QString("invalid parametrs %1").arg(lineList[i+1]);
            return false;
        }
    }
    return true;
}

bool openfile(QFile &file, QString &message){
    if(file.open(QIODevice::ReadOnly)){
        return true;
    }
    message += " File doesn't open";
    return false;
}

bool parsePolygonFromLineBody(const QStringList &lineList, QVector<int> &polygon, QVector<int> &texture, QString &message)
{

}

}
