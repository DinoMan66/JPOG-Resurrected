// AUnitTerritory (SimJP.exe): refreshes the decal and remembers where it was drawn.
#include "AActiveUnit.h"

void AUnitTerritory::UpdateTerritory()
{
    UpdateDecal();
    m_unk3C = m_unk20;
}
