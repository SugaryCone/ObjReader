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
    ObjMesh(
        QVector<QVector3D> _geometricVertices,
        QVector<QVector2D> _textureVertices,
        QVector<int> _polygonVertexIndices,
        QVector<int> _polygonTextureVertexIndices,
        QVector<int> _startPolygonVertexIndices,
        QVector<int> _polygonGroupIndex,
        QVector<QString> _polygonGroupNames);

    QVector<QVector3D> geometricVertices() const;
    QVector<QVector2D> textureVertices() const;
    QVector<int> polygonVertexIndices() const;
    QVector<int> polygonTextureVertexIndices() const;
    QVector<int> startPolygonVertexIndices() const;
    QVector<int> polygonGroupIndex() const;
    QVector<QString> polygonGroupNames() const;
private:
    QVector<QVector3D> m_geometricVertices;
    QVector<QVector2D> m_textureVertices;
    QVector<int> m_polygonVertexIndices;
    QVector<int> m_polygonTextureVertexIndices;
    QVector<int> m_startPolygonVertexIndices;
    QVector<int> m_polygonGroupIndex;
    QVector<QString> m_polygonGroupNames;
};

}

#endif // OBJMESH_H
