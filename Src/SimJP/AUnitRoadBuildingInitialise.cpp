// AUnitRoadBuilding: the values of its unit type.
#include "AUnitRoadBuilding.h"
#include "ABuildingExit.h"
#include "AKinematicsObstructionArray.h"
#include "ARoadPoint.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The obstructions stand where the road that belongs to the first exit is
void AUnitRoadBuilding::InitialiseUnitSpecific()
{
    m_pTypeInfo->GetUnitAttribute(m_unk11C, "AestheticBoost", "Building");
    Toshi::TVector3 position = Toshi::TVector3::VEC_ZERO;
    Toshi::TVector3 facing = Toshi::TVector3::VEC_POSX;
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        ARoadPoint* roadPoint = m_pBuildingExits[i].GetRoadPoint();
        if (roadPoint && roadPoint->IsIntersection())
        {
            position = Toshi::TVector3(roadPoint->GetPosition().m_sX, 0.0f, roadPoint->GetPosition().m_sY);
            roadPoint->ClearAddonPiece();
            roadPoint->SetAttachmentBuilding(true);
            break;
        }
    }
    const PProperties* obstructions = m_pTypeInfo->GetSubSection("Obstructions");
    if (obstructions)
    {
        m_pKinematicsObstructions = new AKinematicsObstructionArray;
        if (!m_pKinematicsObstructions->Initialise(position, facing, obstructions) || m_pKinematicsObstructions->Size() == 0)
        {
            delete m_pKinematicsObstructions;
            m_pKinematicsObstructions = 0;
        }
    }
}
