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
            m_unk3C = 0;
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

} // namespace Toshi
