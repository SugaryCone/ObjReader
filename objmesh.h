#ifndef OBJMESH_H
#define OBJMESH_H

#include <QtCore>
#include <QVector>
#include <QString>
#include <QVector3D>
#include <QVector2D>

namespace ObjReader {

class ObjMesh
{
public:
    QVector<QVector3D> geometricVertices;
    QVector<QVector2D> textureVertices;
    QVector<int> polygonVertexIndices;
    QVector<int> polygonTextureVertexIndices;
    QVector<int> startPolygonVertexIndices;
    QString defaultGroupName = "default";
    QVector<QPair<QString, int>> startGroupPolygonIndices;
    QVector<int> polygonGroupIndex;
    QVector<QString> polyonGroupNames;
    bool hasUv();
};

}

#endif // OBJMESH_H
