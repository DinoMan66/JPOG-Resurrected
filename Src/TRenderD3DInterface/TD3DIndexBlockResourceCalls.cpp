// TIndexBlockResource: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TIndexPoolResource.h"
#include "TIndexBlockResource.h"
#include "TRenderD3DInterface.h"

namespace Toshi {

// A dynamic buffer is filled from front to back; when the indices do not fit any more, it starts again with new memory
bool TIndexBlockResource::Lock(TIndexPoolResourceInterface::LockBuffer* buffer, unsigned short numIndices)
{
    unsigned int size;
    unsigned int lockFlags;
    GetRenderer();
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
        size = numIndices;
        if (m_usMaxIndices < m_uiNextIndex + size)
        {
            lockFlags = D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK;
            buffer->m_uiOffset = 0;
            m_uiNextIndex = size;
        }
        else
        {
            lockFlags = D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK;
            buffer->m_uiOffset = m_uiNextIndex;
            m_uiNextIndex += size;
        }
        break;
    }
    unsigned int byteOffset = buffer->m_uiOffset * 2;
    unsigned int byteSize = size * 2;
    TRenderD3DInterface::TD3DAssert(m_oHAL.m_pD3DIndexBuffer->Lock(byteOffset, byteSize, (unsigned char**)&buffer->m_pIndices, lockFlags),
                                    "Couldn't lock stream index buffer");
    m_uiLockCount++;
    return true;
}

} // namespace Toshi
