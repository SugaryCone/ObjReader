#ifndef OBJMESH_H
#define OBJMESH_H

#include <QtCore>
#include <QMap>
#include <QVector>
#include <QString>
#include <QVector3D>
#include <QVector2D>

enum class ObjToken
{
    Vertex,
    Texture,
    Face,
    Group,
    UnKnown
};

class ObjMesh
{
public:
    QVector<QVector3D> geometricVertices;
    QVector<QVector2D> textureCoords;
    QVector<QVector<int>> faceVertexIndices;
    QVector<QVector<int>> textureCoordsIndices;

    static bool read(QString filename, ObjMesh &mesh, QString &message);
    static bool read(QTextStream &stream, ObjMesh &mesh, QString &message);
private:
    bool isTextureUse = false;

    static bool openfile(QFile &file, QString &message);
    static bool parseTokenFromLine(const QStringList &lineList, ObjToken &Token, QString &message);
    static bool parseVertexFromLineBody(const QStringList &lineList, QVector3D &vertex, QString &message);
    static bool parseTextureFromLineBody(const QStringList &lineList, QVector2D &coord, QString &message);

};

#endif // OBJMESH_H
