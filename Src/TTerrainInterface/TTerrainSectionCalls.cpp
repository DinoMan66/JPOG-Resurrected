// TTerrainSection: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TSysShaderD3D.h"

namespace Toshi {



void TTerrainSection::SetGrass(bool bGrass)
{
    if (bGrass)
        AddFlags(0x100);
    else
        SetFlags(m_uiFlags & ~0x100);
}

} // namespace Toshi
