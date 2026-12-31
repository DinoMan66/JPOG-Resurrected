// Toshi::TIndexFactoryResource - the Direct3D index factory (TRenderD3DInterface.dll).
// Only what the index pools call is declared so far.
#ifndef TINDEXFACTORYRESOURCE_H
#define TINDEXFACTORYRESOURCE_H
#include "TIndexFactoryResourceInterface.h"

namespace Toshi {

class TIndexBlockResource;
class TIndexPoolResource;

class TIndexFactoryResource : public TIndexFactoryResourceInterface
{
public:
    TIndexBlockResource* f1000c050(TIndexPoolResource* pool);                               // a block of the pool's kind with enough space
    TIndexBlockResource* f1000bfb0(unsigned short maxIndices, unsigned int flags);     // a new block
};

} // namespace Toshi
#endif
