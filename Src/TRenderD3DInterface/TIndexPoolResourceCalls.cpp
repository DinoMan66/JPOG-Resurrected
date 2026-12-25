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

} // namespace Toshi
