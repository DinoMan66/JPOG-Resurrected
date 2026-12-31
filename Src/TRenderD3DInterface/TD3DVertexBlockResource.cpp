// Toshi::TVertexBlockResource.
// Source: Z:\Toshi\Source\TRenderD3D\TD3DVertexBlockResource.cpp (recorded in the binary).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TVertexPoolResource.h"
#include "TVertexFactoryResource.h"
#include "TMemory.h"
#include "TRenderD3DInterface.h"
#include "TRenderInterface.h"
#include "TVertexBlockResource.h"

namespace Toshi {

unsigned int TVertexBlockResource::GetFlags()
{
    return m_uiFlags;
}

unsigned int TVertexBlockResource::GetVerticesUsed() const
{
    return m_uiVerticesUsed;
}

unsigned short TVertexBlockResource::GetMaxVertices() const
{
    return m_usMaxVertices;
}

TVertexFactoryResource* TVertexBlockResource::GetFactory()
{
    return m_pFactory;
}

bool TVertexBlockResource::IsLocked()
{
    if (m_uiLockCount > 0)
        return true;
    return false;
}

void TVertexBlockResource::ChildVertexUsedChanged(int delta)
{
    m_uiVerticesUsed += delta;
}

bool TVertexBlockResource::OnLostDevice()
{
    if (!(m_uiFlags & 1))
        Invalidate();
    return true;
}

bool TVertexBlockResource::OnResetDevice()
{
    if (!(m_uiFlags & 1))
        Validate();
    return true;
}

void TVertexBlockResource::Invalidate()
{
    if (IsValid() == true)
    {
        DestroyHAL();
        TResource::Invalidate();
    }
}

bool TVertexBlockResource::AttachPool(TVertexPoolResource* pool)
{
    m_uiVerticesUsed += pool->GetNumVertices();
    pool->SetParent(this);
    if ((GetFlags() & 1) != 0)
        Invalidate();
    return true;
}

bool TVertexBlockResource::DetachPool(TVertexPoolResource* pool)
{
    pool->SetParent(Parent());
    m_uiVerticesUsed -= pool->GetNumVertices();
    if (m_uiVerticesUsed == 0 && Child() == 0)
    {
        GetRenderer()->DestroyResource(this);
        return true;
    }
    return false;
}

int TVertexBlockResource::s_iTotalVertexBufferBytesAllocated;
int TVertexBlockResource::s_iHALMemoryUsage;
int TVertexBlockResource::s_iCurrentNumHALCreated;
int TVertexBlockResource::s_iTotalNumHALCreated;
int TVertexBlockResource::s_iTotalNumHALDestroyed;
int TVertexBlockResource::s_iCurrentVertexBufferBytesAllocated;
int TVertexBlockResource::s_iWastedVertexBufferBytesAllocated;

void TVertexBlockResource::Unlock()
{
    if (m_uiLockCount > 0)
    {
        for (unsigned int stream = 0; stream < m_pFactory->GetVertexFormat()->m_uiNumStreams; stream++)
            TRenderD3DInterface::TD3DAssert(m_oHAL.m_apD3DBuffers[stream]->Unlock(), "Couldn't unlock stream vertex buffer!");
        m_uiLockCount--;
    }
}

void TVertexBlockResource::DestroyHAL()
{
    TMemory::HALMemInfo before;
    TMemory::GetHALMemInfo(before);
    for (unsigned int stream = 0; stream < m_oHAL.m_uiNumStreams; stream++)
    {
        if (m_oHAL.m_apD3DBuffers[stream] != 0)
        {
            SAFE_RELEASE(m_oHAL.m_apD3DBuffers[stream]);
            m_oHAL.m_apD3DBuffers[stream] = 0;
            s_iCurrentNumHALCreated--;
            s_iTotalNumHALDestroyed++;
            s_iCurrentVertexBufferBytesAllocated -= GetMaxVertices() * m_pFactory->GetVertexFormat()->m_aStreamFormats[stream].m_uiVertexSize;
        }
    }
    m_oHAL.m_uiNumStreams = 0;
    TMemory::HALMemInfo after;
    TMemory::GetHALMemInfo(after);
    s_iHALMemoryUsage -= after.m_iUnk28;
    if (s_iHALMemoryUsage > s_iTotalVertexBufferBytesAllocated)
        s_iWastedVertexBufferBytesAllocated = s_iHALMemoryUsage - s_iTotalVertexBufferBytesAllocated;
}

bool TVertexBlockResource::Create(TVertexFactoryResource* factory, unsigned short maxVertices, unsigned int flags)
{
    m_pFactory = factory;
    m_usMaxVertices = maxVertices;
    m_uiFlags = flags;
    return TResource::Create();
}

TVertexBlockResource::~TVertexBlockResource()
{
}

TOSHI_DEFINE_CLASS(TVertexBlockResource, TResource)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TVertexBlockResource)

TVertexBlockResource::TVertexBlockResource()
    : m_pFactory(0), m_uiFlags(0), m_usMaxVertices(0), m_uiNextVertex(0), m_uiVerticesUsed(0), m_uiLockCount(0), m_unk48(0)
{
}

bool TVertexBlockResource::GetHAL(HALBuffer* buffer)
{
    if (Validate() == true)
    {
        *buffer = m_oHAL;
        return true;
    }
    return false;
}

} // namespace Toshi
