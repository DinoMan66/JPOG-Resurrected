// TVertexPoolResource: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TVertexPoolResource.h"
#include "TVertexBlockResource.h"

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

} // namespace Toshi
