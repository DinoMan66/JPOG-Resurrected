// AMission: the sets of species that an objective can ask for.
#include "AMission.h"
#include "ADinoInfo.h"
#include "TSystem.h"

bool AMission::IsSpeciesInSet(int set, const ADinoInfo* info) const
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    bool inSet = false;
    switch (set)
    {
    case 0:
        if (info->m_oTypeName == pool->Get("trex") || info->m_oTypeName == pool->Get("raptor") ||
               info->m_oTypeName == pool->Get("brach") || info->m_oTypeName == pool->Get("tricera") ||
               info->m_oTypeName == pool->Get("dilopho") || info->m_oTypeName == pool->Get("para") ||
               info->m_oTypeName == pool->Get("galli"))
        {
            inSet = true;
        }
        break;
    case 1:
        inSet = false;
        break;
    case 2:
        inSet = false;
        break;
    case 3:
        if (info->m_oTypeName == pool->Get("TRex"))
        {
            inSet = true;
        }
        break;
    case 4:
        if (info->m_uiDinoClass == 3 || info->m_uiDinoClass == 2)
        {
            inSet = true;
        }
        break;
    case 5:
        if (info->m_uiDinoClass == 1 || info->m_uiDinoClass == 0)
        {
            inSet = true;
        }
        break;
    case 6:
        inSet = true;
        break;
    default:
        inSet = false;
        break;
    }
    return inSet;
}
