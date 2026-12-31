// TVertexPoolResource: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TVertexPoolResource.h"
#include "TVertexBlockResource.h"
#include "TVertexFactoryResource.h"

namespace Toshi {

// The block supplies the buffers, the pool its own offset in them.
bool TVertexPoolResource::GetHAL(TVertexBlockResource::HALBuffer* buffer)
{
    if (Validate() == true)
    {
        if (GetVertexBlock()->GetHAL(buffer) == true)
        {
            buffer->m_usVertexOffset = m_usVertexOffset;
            return true;
        }
    }
    return false;
}

// Static vertices are written to the copy that the pool keeps; the others go straight to the buffer of the block
bool TVertexPoolResource::Lock(LockBuffer* buffer)
{
    m_unk60++;
    if (m_usLockCount++ == 0)
    {
        switch (GetFlags() & 7)
        {
        case 1:
            buffer->m_uiNumStreams = GetFactory()->GetVertexFormat()->m_uiNumStreams;
            for (unsigned int stream = 0; stream < GetFactory()->GetVertexFormat()->m_uiNumStreams; stream++)
                buffer->m_apStreams[stream] = m_apManagedStreams[stream];
            return true;
        case 2:
            Validate();
            if (GetVertexBlock()->Lock(buffer, 0) == true)
            {
                m_usVertexOffset = buffer->m_uiOffset;
                return true;
            }
            break;
        case 4:
            Validate();
            if (GetVertexBlock()->Lock(buffer, GetMaxVertices()) == true)
            {
                m_usVertexOffset = buffer->m_uiOffset;
                return true;
            }
            break;
        }
    }
    return false;
}

// The block is told how many vertices the pool uses now
void TVertexPoolResource::Unlock(unsigned short newNumVertices)
{
    if (m_usLockCount > 0)
    {
        if (--m_usLockCount == 0)
        {
            int delta = newNumVertices - m_usNumVertices;
            if (delta != 0 && Parent() != 0 && Parent()->IsA(TVertexBlockResource::m_sClass))
                static_cast<TVertexBlockResource*>(Parent())->ChildVertexUsedChanged(delta);
            m_usNumVertices = newNumVertices;
            if (GetFlags() & 6)
                GetVertexBlock()->Unlock();
            else if (GetFlags() & 1)
                Validate();
        }
    }
}

} // namespace Toshi
