#include "objmesh.h"

namespace ObjReader {

bool ObjMesh::hasUv() const
{
    return !m_textureVertices.empty();
}

ObjMesh::ObjMesh(
    QVector<QVector3D> _geometricVertices,
    QVector<QVector2D> _textureVertices,
    QVector<int> _polygonVertexIndices,
    QVector<int> _polygonTextureVertexIndices,
    QVector<int> _startPolygonVertexIndices,
    QVector<int> _polygonGroupIndex,
    QVector<QString> _polygonGroupNames) :
    m_geometricVertices(_geometricVertices),
    m_textureVertices(_textureVertices),
    m_polygonVertexIndices(_polygonVertexIndices),
    m_polygonTextureVertexIndices(_polygonTextureVertexIndices),
    m_startPolygonVertexIndices(_startPolygonVertexIndices),
    m_polygonGroupIndex(_polygonGroupIndex),
    m_polygonGroupNames(_polygonGroupNames)
{}

QVector<QVector3D> ObjMesh::geometricVertices() const
{
    return m_geometricVertices;
}

QVector<QVector2D> ObjMesh::textureVertices() const
{
    return m_textureVertices;
}

QVector<int> ObjMesh::polygonVertexIndices() const
{
    return m_polygonVertexIndices;
}

QVector<int> ObjMesh::polygonTextureVertexIndices() const
{
    return m_polygonTextureVertexIndices;
}

QVector<int> ObjMesh::startPolygonVertexIndices() const
{
    return m_startPolygonVertexIndices;
}

QVector<int> ObjMesh::polygonGroupIndex() const
{
    return m_polygonGroupIndex;
}

QVector<QString> ObjMesh::polygonGroupNames() const
{
    return m_polygonGroupNames;
}

}
