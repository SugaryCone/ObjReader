#ifndef OBJMESH_H
#define OBJMESH_H

#include <QtCore>
#include <QMap>
#include <QVector>
#include <QString>
#include <QVector3D>
#include <QVector2D>

enum class objToken
{
    Vertex,
    Texture,
    Face,
    Group,
    Fail
};

class ObjMesh
{
public:
    QVector<QVector3D> geometricVertices;
    QVector<QVector2D> textureCoords;
    QVector<QVector<int>> faceVertexIndices;
    QVector<QVector<int>> textureCoordsIndices;

    ObjMesh();
    ~ObjMesh();

    static bool read(QString filename, ObjMesh& mesh, QString& message);
    static bool read(QTextStream& stream, ObjMesh& mesh, QString& message);
private:
    // static QMap<QString, objToken> mapStringToken;
    static const int vertexCount = 3;
    static const int textureCount = 2;
    bool isTextureUse;

    static bool openfile(QFile& file, QString& message);
    static bool getLineToken(QStringList& lineList, objToken& Token, QString& message);
    static bool getVertexLineBody(QStringList& lineList, QVector3D& vertex, QString& message);
    static bool getTextureLineBody(QStringList& lineList, QVector2D& coord, QString& message);

};

// QMap<QString, objToken> ObjMesh::mapStringToken = {
//     {"v", objToken::Vertex},
//     {"vt", objToken::Texture},
//     {"f", objToken::Face},
//     {"g", objToken::Group}
// };

#endif // OBJMESH_H
