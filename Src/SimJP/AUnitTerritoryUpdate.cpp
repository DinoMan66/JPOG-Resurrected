// AUnitTerritory (SimJP.exe): refreshes the decal and remembers where it was drawn.
#include "AUnitTerritory.h"

void AUnitTerritory::UpdateTerritory()
{
    UpdateDecal();
    m_oDecalCentre = m_oCentre;
}

bool AUnitTerritory::IsValidPosition(const Toshi::TVector3& position)
{
    if (position.MagnitudeSq() > 25.0f)
    {
        return true;
    }
    return false;
}
