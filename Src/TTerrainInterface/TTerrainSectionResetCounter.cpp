// TTerrainSection::ResetCounter (TU-split rule, MATCHING_NOTES).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"

namespace Toshi {

// The counter stamps of all sections start again, with their other system flags
void __stdcall TTerrainSection::ResetCounter(TTerrainInterface& terrain)
{
    THeightField* heightField = terrain.m_pHeightField;
    for (unsigned int z = 0; z < heightField->GetFieldSectionsZ(); z++) {
        for (unsigned int x = 0; x < heightField->GetFieldSectionsX(); x++) {
            terrain.GetSection(x, z)->m_uiSystemFlags = 0;
        }
    }
}

} // namespace Toshi
