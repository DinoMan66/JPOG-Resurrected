// TResource functions that call the class's own small members instead of inlining them
// (the members are defined in TResource.cpp).
#define TRENDERINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TResource.h"

namespace Toshi {

bool TResource::IsValid()                                               // 0x12f20
{
    if (!IsCreated())
        return false;
    return (m_iFlags & FLAG_VALID) != 0;
}

} // namespace Toshi
