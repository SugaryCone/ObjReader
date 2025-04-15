#include "objmesh.h"

namespace ObjReader {

bool ObjMesh::hasUv()
{
    return !this->textureVertices.empty();
}

}
