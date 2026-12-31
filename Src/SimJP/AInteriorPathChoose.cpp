// AInteriorPath: choosing the next path and its start position.
#include "AInteriorPath.h"
#include "TAnimation.h"
#include "AParkManager.h"
#include "AUnitBuilding.h"

AInteriorPath::AInteriorPath()
    : m_ucNumUsers(0), m_fUserSpacedTime(0.0f), m_fCurrentQueueStop(Toshi::TMath::MAXFLOAT)
{
}

bool AInteriorPath::IsPathAvailable(AUnitBuilding& building, AUnit& unit, AUserData& user)
{
    if (!IsPathAllowed(unit, user) || !IsPathNonFull(building) || !IsPathSpaced(unit, user) || !IsPathEntryUnlocked(unit, user))
    {
        return false;
    }
    return IsPathStartAnimationUnlocked(building, unit) ? true : false;
}

bool AInteriorPath::IsNetworkAllowed(AUnitBuilding& building, AUnit& unit, AUserData& user)
{
    if (!IsPathAllowed(unit, user))
    {
        return false;
    }
    if (m_pData->m_cNumNextPaths <= 0)
    {
        return true;
    }
    AInteriorNetwork& network = building.GetInteriorNetworkForIndex(m_pData->m_cNetworkIndex);
    for (int i = 0; i < m_pData->m_cNumNextPaths; i++)
    {
        if (network.m_ppPaths[m_pData->m_acNextPaths[i]]->IsNetworkAllowed(building, unit, user))
        {
            return true;
        }
    }
    return false;
}

void AInteriorPath::GetPathStartPosition(AUnitBuilding& building, Toshi::TVector3& position, Toshi::TVector3& direction)
{
    if (m_pData->m_pAnimation)
    {
        GetPathPosition(building, 0.0f, position, direction, 0, 0);
        return;
    }
    GetFakePathPosition(building, position, direction);
}

void AInteriorPath::GetPathMidPosition(AUnitBuilding& building, float time, Toshi::TVector3& position, Toshi::TVector3& direction)
{
    if (m_pData->m_pAnimation)
    {
        GetPathPosition(building, time, position, direction, 0, 0);
        return;
    }
    GetFakePathPosition(building, position, direction);
}

AInteriorPath* AInteriorPath::GetLinkedBuildingPath(AUnitBuilding& building, AUnitBuilding& linkedBuilding)
{
    int path = m_pData->m_cEndExitIndex;
    AInteriorNetwork& network = building.GetInteriorNetworkForIndex(m_pData->m_cNetworkIndex);
    return linkedBuilding.GetInteriorNetworkForType(network.m_eNetworkType)->m_ppPaths[path];
}

bool AInteriorPath::IsPathSpaced(AUnit& unit, AUserData& user)
{
    return AParkManager::GetParkTime()->GetTotalParkTime() >= m_fUserSpacedTime;
}

void AInteriorPath::GetPathEndPosition(AUnitBuilding& building, Toshi::TVector3& position, Toshi::TVector3& direction)
{
    if (m_pData->m_pAnimation)
    {
        GetPathPosition(building, m_pData->m_pAnimation->GetLength() - Toshi::TMath::FLOATEPSILON, position, direction, 0, 0);
        return;
    }
    GetFakePathPosition(building, position, direction);
}
