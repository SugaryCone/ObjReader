#include "objmesh.h"

namespace ObjReader {

bool ObjMesh::hasUv() const
{
    return !textureVertices.empty();
}

}
