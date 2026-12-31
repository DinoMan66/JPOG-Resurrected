// TD3DVertexBlockResource: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TVertexPoolResource.h"
#include "TVertexFactoryResource.h"
#include "TMemory.h"
#include "TRenderD3DInterface.h"
#include "TRenderInterface.h"
#include "TVertexBlockResource.h"

namespace Toshi {

bool TVertexBlockResource::CreateHAL()
{
    DestroyHAL();
    TVertexFactoryFormat* format = m_pFactory->GetVertexFormat();
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)GetRenderer();
    m_oHAL.m_uiNumStreams = format->m_uiNumStreams;
    for (unsigned int stream = 0; stream < m_oHAL.m_uiNumStreams; stream++)
    {
        unsigned int bufferSize = m_usMaxVertices * format->m_aStreamFormats[stream].m_uiVertexSize;
        unsigned int usage = D3DUSAGE_WRITEONLY;
        if ((m_uiFlags & 1) == 0)
        {
            usage = D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC;
            m_uiNextVertex = 0;
        }
        if (renderer->GetCurrentDevice()->SupportsHardwareTransfomations() == false)
            usage |= D3DUSAGE_SOFTWAREPROCESSING;
        int pool = ((m_uiFlags & 1) != 0) ? D3DPOOL_MANAGED : D3DPOOL_DEFAULT;
        long result = renderer->GetD3DDevice()->CreateVertexBuffer(bufferSize, usage, 0, pool, (void**)&m_oHAL.m_apD3DBuffers[stream]);
        TRenderD3DInterface::TD3DAssert(result, "Unable to create a new vertex buffer!");
        if (result < 0)
            return false;
        TMemory::HALMemInfo info;
        TMemory::GetHALMemInfo(info);
        s_iTotalVertexBufferBytesAllocated += bufferSize;
        s_iHALMemoryUsage += info.m_iUnk28;
        s_iCurrentNumHALCreated++;
        s_iTotalNumHALCreated++;
        s_iCurrentVertexBufferBytesAllocated += bufferSize;
        if (s_iHALMemoryUsage > s_iTotalVertexBufferBytesAllocated)
            s_iWastedVertexBufferBytesAllocated = s_iHALMemoryUsage - s_iTotalVertexBufferBytesAllocated;
    }
    return true;
}

// Only static vertices can share a block
bool TVertexBlockResource::CanFit(TVertexPoolResource* pool)
{
    if (m_uiFlags & 1)
    {
        if (pool->GetFlags() & 1)
        {
            if (m_uiVerticesUsed + pool->GetNumVertices() <= m_usMaxVertices)
                return true;
            return false;
        }
    }
    else if (m_uiFlags & 4)
    {
        if (pool->GetFlags() & 4)
            return false;
    }
    return false;
}

// A dynamic buffer is filled from front to back; when the vertices do not fit any more, it starts again with new memory
bool TVertexBlockResource::Lock(TVertexPoolResourceInterface::LockBuffer* buffer, unsigned short numVertices)
{
    unsigned int size;
    unsigned int lockFlags;
    GetRenderer();
    buffer->m_uiNumStreams = m_pFactory->GetVertexFormat()->m_uiNumStreams;
    switch (m_uiFlags & 7)
    {
    case 1:
        buffer->m_uiOffset = 0;
        size = 0;
        lockFlags = D3DLOCK_NOSYSLOCK;
        break;
    case 2:
        Validate();
        buffer->m_uiOffset = 0;
        size = 0;
        lockFlags = D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK;
        break;
    case 4:
        Validate();
        size = numVertices;
        if (m_uiNextVertex + size > m_usMaxVertices)
        {
            lockFlags = D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK;
            buffer->m_uiOffset = 0;
            m_uiNextVertex = size;
        }
        else
        {
            lockFlags = D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK;
            buffer->m_uiOffset = m_uiNextVertex;
            m_uiNextVertex += size;
        }
        break;
    }
    for (unsigned int stream = 0; stream < buffer->m_uiNumStreams; stream++)
    {
        unsigned int vertexSize = m_pFactory->GetVertexFormat()->m_aStreamFormats[stream].m_uiVertexSize;
        size *= vertexSize;     // grows with every stream (the game only uses one)
        TRenderD3DInterface::TD3DAssert(m_oHAL.m_apD3DBuffers[stream]->Lock(buffer->m_uiOffset * vertexSize, size, &buffer->m_apStreams[stream], lockFlags),
                                        "Couldn't lock stream vertex buffer");
    }
    m_uiLockCount++;
    return true;
}

} // namespace Toshi
