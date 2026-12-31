// TIndexBlockResource: Validate. In a file of its own: it calls the other members out of line.
#define TRENDERD3DINTERFACE_EXPORTS
#include <string.h>
#include "TNewDelete.h"
#include "TIndexPoolResource.h"
#include "TIndexBlockResource.h"
#include "TIndexFactoryResource.h"

namespace Toshi {

// The locked memory of a static block, and how much of it the pools have filled
struct TIndexBlockFill                                                  // name: guess
{
    /* 0x00 */ TIndexBlockResource* m_pBlock;
    /* 0x04 */ TIndexPoolResourceInterface::LockBuffer m_oBuffer;
};

// Copies the indices of a static pool behind those of the pools before it
bool __stdcall f1000b5a0(TResource* resource, void* userData)
{
    TIndexBlockFill* fill = static_cast<TIndexBlockFill*>(userData);
    TIndexPoolResource* pool = static_cast<TIndexPoolResource*>(resource);
    if (pool->GetClass().IsA(TIndexPoolResource::m_sClass) && (pool->GetFlags() & 1))
    {
        pool->m_usIndexOffset = fill->m_oBuffer.m_uiOffset;
        fill->m_oBuffer.m_uiOffset += pool->GetNumIndices();
        memcpy(fill->m_oBuffer.m_pIndices + pool->m_usIndexOffset, pool->GetManagedBuffer(), pool->GetNumIndices() * sizeof(unsigned short));
    }
    return true;
}

// Makes the Direct3D buffer again; a static one is filled from the copies that its pools keep
bool TIndexBlockResource::Validate()
{
    if (IsValid() == true)
    {
        return true;
    }
    if (!CreateHAL())
    {
        return false;
    }
    if (GetFlags() & 1)
    {
        TIndexBlockFill fill;
        if (Lock(&fill.m_oBuffer, 0) == true)
        {
            fill.m_pBlock = this;
            RecurseSimple(f1000b5a0, this, &fill);
            Unlock();
        }
    }
    return TResource::Validate();
}

} // namespace Toshi
