#ifndef OBJMESH_H
#define OBJMESH_H

#include <QtCore>
#include <QMap>
#include <QVector>
#include <QString>
#include <QVector3D>
#include <QVector2D>

namespace ObjReader {

enum class ObjToken
{
    Vertex,
    Texture,
    Face,
    Group,
    Unknown
};

class ObjMesh
{

public:
    QVector<QVector3D> geometricVertices;
    QVector<QVector2D> textureCoords;
    QVector<int> polygonVertexIndices;
    QVector<int> polygonTextureIndices;
    bool isTextureUse = false;

};

bool read(QString filename, ObjMesh &mesh, QString &message);
bool read(QTextStream &stream, ObjMesh &mesh, QString &message);

bool openfile(QFile &file, QString &message);
bool parseTokenFromLine(const QStringList &lineList, ObjToken &Token, QString &message);
bool parseVertexFromLineBody(const QStringList &lineList, QVector3D &vertex, QString &message);
bool parsePolygonFromLineBody(const QStringList &lineList, QVector<int> &polygon, QVector<int> &texture, QString &message);
bool parseTextureFromLineBody(const QStringList &lineList, QVector2D &coord, QString &message);

}
#endif // OBJMESH_H
