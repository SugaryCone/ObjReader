#ifndef OBJMESH_H
#define OBJMESH_H

#include <QVector>
#include <QString>
#include <QVector3D>
#include <QVector2D>

namespace ObjReader {

class ObjMesh
{
public:
    bool hasUv() const;
//     QVector<QVector3D> getGeometricVertices() const;
//     QVector<QVector2D> getTextureVertices() const;
//     QVector<int> getPolygonVertexIndices() const;
//     QVector<int> getPolygonTextureVertexIndices() const;
//     QVector<int> getStartPolygonVertexIndices() const;
//     QVector<int> getPolygonGroupIndex() const;
//     QVector<QString> getPolygonGroupNames() const;
// private:
    QVector<QVector3D> geometricVertices;
    QVector<QVector2D> textureVertices;
    QVector<int> polygonVertexIndices;
    QVector<int> polygonTextureVertexIndices;
    QVector<int> startPolygonVertexIndices;
    QVector<int> polygonGroupIndex;
    QVector<QString> polygonGroupNames;
};

}

#endif // OBJMESH_H
