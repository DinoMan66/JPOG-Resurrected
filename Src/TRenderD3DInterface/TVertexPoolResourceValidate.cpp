// TVertexPoolResource: Validate. In a file of its own: Lock and GetHAL call it out of line.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TVertexPoolResource.h"
#include "TVertexBlockResource.h"
#include "TVertexFactoryResource.h"

namespace Toshi {

// Finds a place for the pool in a block that has space for it, or makes a new one
bool TVertexPoolResource::Validate()
{
    if (IsValid() == true)
    {
        return true;
    }
    TVertexBlockResource* block = GetFactory()->f1000ad70(this);
    if (!block)
    {
        unsigned short maxVertices;
        unsigned int flags;
        switch (GetFlags() & 7)
        {
        case 1:
            flags = 1;
            maxVertices = GetFactory()->GetMaxStaticVertices();
            break;
        case 2:
            flags = 2;
            maxVertices = GetMaxVertices();
            break;
        case 4:
            flags = 4;
            maxVertices = GetMaxVertices();
            break;
        }
        block = GetFactory()->f1000acd0(maxVertices, flags);
        if (!block)
        {
            return false;
        }
    }
    block->AttachPool(this);
    return TResource::Validate();
}

} // namespace Toshi
