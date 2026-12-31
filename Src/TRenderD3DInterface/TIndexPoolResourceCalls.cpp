// TIndexPoolResource: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TIndexPoolResource.h"
#include "TIndexBlockResource.h"

namespace Toshi {

// The block supplies the buffers, the pool its own offset in them.
bool TIndexPoolResource::GetHAL(TIndexBlockResource::HALBuffer* buffer)
{
    if (Validate() == true)
    {
        if (GetIndexBlock()->GetHAL(buffer) == true)
        {
            buffer->m_usIndexOffset = m_usIndexOffset;
            return true;
        }
    }
    return false;
}

// Static indices are written to the copy that the pool keeps; the others go straight to the buffer of the block
bool TIndexPoolResource::Lock(LockBuffer* buffer)
{
    m_unk44++;
    if (m_usLockCount++ == 0)
    {
        switch (GetFlags() & 7)
        {
        case 1:
            buffer->m_pIndices = m_pManagedBuffer;
            return true;
        case 2:
            Validate();
            if (GetIndexBlock()->Lock(buffer, 0) == true)
            {
                m_usIndexOffset = buffer->m_uiOffset;
                return true;
            }
            break;
        case 4:
            Validate();
            if (GetIndexBlock()->Lock(buffer, GetMaxIndices()) == true)
            {
                m_usIndexOffset = buffer->m_uiOffset;
                return true;
            }
            break;
        }
    }
    return false;
}

// The block is told how many indices the pool uses now
void TIndexPoolResource::Unlock(unsigned short newNumIndices)
{
    if (m_usLockCount > 0)
    {
        if (--m_usLockCount == 0)
        {
            int delta = newNumIndices - m_usNumIndices;
            if (delta != 0 && Parent() != 0 && Parent()->IsA(TIndexBlockResource::m_sClass))
                static_cast<TIndexBlockResource*>(Parent())->ChildIndexUsedChanged(delta);
            m_usNumIndices = newNumIndices;
            if (GetFlags() & 6)
                GetIndexBlock()->Unlock();
            else if (GetFlags() & 1)
                Validate();
        }
    }
}

} // namespace Toshi
