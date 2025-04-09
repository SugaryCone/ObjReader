#include "objmesh.h"

ObjMesh::ObjMesh() {
    geometricVertices = QVector<QVector3D>();
    textureCoords = QVector<QVector2D>();
    faceVertexIndices = QVector<QVector<int>>();
    textureCoordsIndices = QVector<QVector<int>>();
}

ObjMesh::~ObjMesh(){

}

bool ObjMesh::read(QString filename, ObjMesh& mesh, QString& message) {
    QString errMessage = "Error:\n";
    QFile objFile(filename);
    if(openfile(objFile, errMessage)){
        QTextStream objStream(&objFile);
        read(objStream, mesh, message);
    }
    return false;
}

bool ObjMesh::read(QTextStream& stream, ObjMesh& mesh, QString& message) {
    QString line;
    QStringList lineList;
    objToken token;
    int lineCounter = 1;
    while(!stream.atEnd()){
        lineCounter++;
        line = stream.readLine();
        lineList = line.split(' ', Qt::SkipEmptyParts);
        if(lineList.isEmpty())
            continue;
        if(getLineToken(lineList, token, message)){
            if(token == objToken::Vertex){
                QVector3D vertex;
                if(!getVertexLineBody(lineList, vertex, message)){
                    message += " line: " + QString::number(lineCounter) + "\n";
                    return false;
                }
                mesh.geometricVertices.append(vertex);
            }
            if(token == objToken::Texture){
                QVector2D coord;
                if(!getTextureLineBody(lineList, coord, message)){
                    message += " line: " + QString::number(lineCounter) + "\n";
                    return false;
                }
                mesh.textureCoords.append(coord);
            }
        }
        else{
            message += " line: " + QString::number(lineCounter) + "\n";
            return false;
        }
        return true;
    }
    return false;
}

bool ObjMesh::getLineToken(QStringList& lineList, objToken& token, QString& message){
    QString head = lineList[0];
    if(head == "v")
        token = objToken::Vertex;
    else if(head == "vt")
        token = objToken::Texture;
    else if(head == "f")
        token = objToken::Face;
    else if(head == "g")
        token = objToken::Group;
    else {
        message += "Unexpected token\n";
        token = objToken::Fail;
        return false;
    }
    return true;
}

bool ObjMesh::getVertexLineBody(QStringList& lineList, QVector3D& vertex, QString& message){
    bool parseFlag = false;
    if(lineList.count() == vertexCount + 1){
        for(int i = 0; i < vertexCount; i++){
            float param = lineList[i+1].toFloat(&parseFlag);
            if(parseFlag)
                vertex[i] = param;
            else{
                message += "invalid parametrs";
                return false;
            }
        }
        return true;
    }
    message += "Not enough parametrs\n";
    return false;
}

bool ObjMesh::getTextureLineBody(QStringList& lineList, QVector2D& coord, QString& message){
    bool parseFlag = false;
    if(lineList.count() == textureCount + 1){
        for(int i = 0; i < textureCount; i++){
            float param = lineList[i+1].toFloat(&parseFlag);
            if(parseFlag)
                coord[i] = param;
            else{
                message += "invalid parametrs";
                return false;
            }
        }
        return true;
    }
    message += "Not enough parametrs\n";
    return false;
}

bool ObjMesh::openfile(QFile& file, QString& message){
    if(file.open(QIODevice::ReadOnly)){
        return true;
    }
    message += "File doesn't open\n";
    return false;
}


