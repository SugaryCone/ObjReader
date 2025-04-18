#ifndef OBJMESHTOOLS_H
#define OBJMESHTOOLS_H
#include "objmesh.h"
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
    NotImplemented,
    Unknown
};

const QStringList notImplementedTokens = {
    "mtllib",
    "usemtl",
    "s", "curv", "surf",
    "vn", "vp", "l", "o"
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

bool parseTextureFromLineBody(
    const QStringList &lineList,
    QVector2D &coord,
    QString &message);

bool parseGroupName(
    const QStringList &lineList,
    QString &groupName,
    QString &message);

bool checkIndicesInRange(
    const QVector<int> &indices,
    int range,
    QString &message);

QVector<int> buildTriangleVertexIndices(
    const QVector<int> &polygonVertexIndices,
    const QVector<int> &polygonStart);

QVector<float> packTriangleVertexCoordsToFlat(
    const QVector<QVector3D> &vertices,
    const QVector<int> &polygonVertexIndices);

QVector<float> buildTriangleNormalOfFlatTriangleVertices(
    const QVector<QVector3D> &vertices,
    const QVector<int> &polygonTriangleVertexIndices);

}



#endif // OBJMESHTOOLS_H
