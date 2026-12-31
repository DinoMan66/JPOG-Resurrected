// Toshi::TVertexFactoryResource - the Direct3D vertex factory (TRenderD3DInterface.dll).
// Only the base class is declared so far: the vertex blocks and pools use its vertex format.
#ifndef TVERTEXFACTORYRESOURCE_H
#define TVERTEXFACTORYRESOURCE_H
#include "TVertexFactoryResourceInterface.h"

namespace Toshi {

class TVertexBlockResource;
class TVertexPoolResource;

class TVertexFactoryResource : public TVertexFactoryResourceInterface
{
public:
    TVertexBlockResource* f1000ad70(TVertexPoolResource* pool);                               // a block of the pool's kind with enough space
    TVertexBlockResource* f1000acd0(unsigned short maxVertices, unsigned int flags);     // a new block
};

} // namespace Toshi
#endif
