// TIndexPoolResource: Validate. In a file of its own: Lock and GetHAL call it out of line.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TIndexPoolResource.h"
#include "TIndexBlockResource.h"
#include "TIndexFactoryResource.h"

namespace Toshi {

// Finds a place for the pool in a block that has space for it, or makes a new one
bool TIndexPoolResource::Validate()
{
    if (IsValid() == true)
    {
        return true;
    }
    TIndexBlockResource* block = GetFactory()->f1000c050(this);
    if (!block)
    {
        unsigned short maxIndices;
        unsigned int flags;
        switch (GetFlags() & 7)
        {
        case 1:
            flags = 1;
            maxIndices = GetFactory()->GetMaxStaticIndices();
            break;
        case 2:
            flags = 2;
            maxIndices = GetMaxIndices();
            break;
        case 4:
            flags = 4;
            maxIndices = GetMaxIndices();
            break;
        }
        block = GetFactory()->f1000bfb0(maxIndices, flags);
        if (!block)
        {
            return false;
        }
    }
    block->AttachPool(this);
    return TResource::Validate();
}

} // namespace Toshi
