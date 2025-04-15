#ifndef OBJMESH_H
#define OBJMESH_H

#include <QtCore>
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
    Comment,
    NotImplemented, // NotImplemented
    Unknown
};

class ObjMesh
{
public:
    QVector<QVector3D> geometricVertices;
    QVector<QVector2D> textureVertices; //! REVIEW: coords -> Vertices
    QVector<int> polygonVertexIndices;
    QVector<int> polygonTextureVertexIndices; //! REVIEW:  polygonTextureVertexIndices
    QVector<int> startPolygonVertexIndices;
    QString defaultGroupName = "default";
    QVector<QPair<QString, int>> startGroupPolygonIndices;
    //! REVIEW: method bool hasUv();
    bool hasUv();
};

const QStringList notImplementedTokens = {
    "mtllib",
    "usemtl",
    "s", "curv", "surf",
    "vn", "vp", "l", "o",
    "#pivot"
};

bool read(
    const QString &filename,
    ObjMesh &mesh,
    QString &message);

bool read(
    QTextStream &stream,
    ObjMesh &mesh,
    QString &message);

bool openfileOrAppendErrorMessage(QFile &file, QString &message);

bool parseTokenFromLine(
    const QStringList &lineList,
    ObjToken &Token,
    QString &message);

bool parseVertexFromLineBody(
    const QStringList &lineList,
    QVector3D &vertex,
    QString &message);

bool parsePolygon(
    const QStringList &lineList,
    QVector<int> &VertexIndices,
    QVector<int> &TextureIndices,
    bool isTextureUse,
    QString &message);

bool parseTexturedPolygon(
    const QStringList &lineList,
    QVector<int> &VertexIndices,
    QVector<int> &TextureIndices,
    QString &message);

bool parseTextureFromLineBody(
    const QStringList &lineList,
    QVector2D &coord,
    QString &message);

bool parseGroupName(
    const QStringList &lineList,
    QString &groupName,
    QString &message);

bool checkIndicesInRange(const QVector<int> &indices, int range);

}

#endif // OBJMESH_H
