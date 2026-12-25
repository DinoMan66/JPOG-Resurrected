// AIndexedAccessor: its constructors, which the original calls out of line.
#include "ABaseAccessor.h"

AIndexedAccessor::AIndexedAccessor(const char* name, int* const indices, int numIndices, GetFunction get, SetFunction set,
                                   CanModifyFunction canModify, SetFunction modify)
    : ABaseAccessor(name), m_iNumIndices(numIndices), m_pfnGet(get), m_pfnSet(set), m_pfnCanModify(canModify), m_pfnModify(modify)
{
    for (int i = 0; i < m_iNumIndices; i++)
    {
        m_aiIndices[i] = indices[i];
    }
}

AIndexedAccessor::AIndexedAccessor(const char* name, int index, GetFunction get, SetFunction set, CanModifyFunction canModify,
                                   SetFunction modify)
    : ABaseAccessor(name), m_iNumIndices(1), m_pfnGet(get), m_pfnSet(set), m_pfnCanModify(canModify), m_pfnModify(modify)
{
    m_aiIndices[0] = index;
}
