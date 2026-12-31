// TVertexBlockResource: Validate. In a file of its own: it calls the other members out of line.
#define TRENDERD3DINTERFACE_EXPORTS
#include <string.h>
#include "TNewDelete.h"
#include "TVertexPoolResource.h"
#include "TVertexBlockResource.h"
#include "TVertexFactoryResource.h"

namespace Toshi {

// The locked memory of a static block, and how much of it the pools have filled
struct TVertexBlockFill                                                  // name: guess
{
    /* 0x00 */ TVertexBlockResource* m_pBlock;
    /* 0x04 */ TVertexPoolResourceInterface::LockBuffer m_oBuffer;
};

// Copies the vertices of a static pool behind those of the pools before it
bool __stdcall f1000a210(TResource* resource, void* userData)
{
    TVertexBlockFill* fill = static_cast<TVertexBlockFill*>(userData);
    TVertexPoolResource* pool = static_cast<TVertexPoolResource*>(resource);
    if (pool->GetClass().IsA(TVertexPoolResource::m_sClass) && (pool->GetFlags() & 1))
    {
        TVertexFactoryFormat* format = pool->GetFactory()->GetVertexFormat();
        pool->m_usVertexOffset = fill->m_oBuffer.m_uiOffset;
        fill->m_oBuffer.m_uiOffset += pool->GetNumVertices();
        for (unsigned int i = 0; i < format->m_uiNumStreams; i++)
        {
            unsigned short vertexSize = format->m_aStreamFormats[i].m_uiVertexSize;
            memcpy(fill->m_oBuffer.m_apStreams[i] + vertexSize * pool->m_usVertexOffset, pool->GetManagedStream(i), pool->GetNumVertices() * vertexSize);
        }
    }
    return true;
}

// Makes the Direct3D buffer again; a static one is filled from the copies that its pools keep
bool TVertexBlockResource::Validate()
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
        TVertexBlockFill fill;
        if (Lock(&fill.m_oBuffer, 0) == true)
        {
            fill.m_pBlock = this;
            RecurseSimple(f1000a210, this, &fill);
            Unlock();
        }
    }
    return TResource::Validate();
}

} // namespace Toshi
