// AInteriorPath: creation, and which path a user takes next.
#include "AInteriorPath.h"
#include "ABuildingExit.h"
#include "AUnitBuilding.h"
#include "TNewDelete.h"

AInteriorPath::AUserData::AUserData()
    : m_pCurrentPath(0), m_fTime(0.0f), m_fSpecialTime(0.0f), m_cNetworkIndex(-1), m_cPathIndex(-1), m_ucFlags(0), m_unk10(0)
{
}

void AInteriorPath::Create(AUnitBuilding& building, AInteriorPathData* data)
{
    m_pData = data;
    if (GetEndBuildingExitIndex() != -1 && !IsConnectedToLinkedBuilding() && DoesHaveAnimation() == true)
    {
        ABuildingExit* exit = building.GetBuildingExitForIndex(GetEndBuildingExitIndex());
        Toshi::TVector3 position;
        Toshi::TVector3 direction;
        GetPathEndPosition(building, position, direction);
        direction.Negate();
        exit->SetPosition(position, direction);
    }
    if (m_pData->m_iStartExitIndex != -1)
    {
        AInteriorLink* link = new AInteriorLink(m_pData->m_cNetworkIndex, m_pData->m_iPathIndex);
        ABuildingExit* exit = building.GetBuildingExitForIndex(m_pData->m_iStartExitIndex);
        exit->AddInteriorLink(link);
        if (DoesHaveAnimation() == true)
        {
            Toshi::TVector3 position;
            Toshi::TVector3 direction;
            GetPathStartPosition(building, position, direction);
            exit->SetPosition(position, direction);
        }
    }
}

// Picks one of the paths that the user can go on to. The user does not count on this path while the others are tested.
bool AInteriorPath::AcquireNextPath(AUnitBuilding& building, AUnit& unit, AUserData& user, AInteriorPath*& nextPath)
{
    ModifyNumUsers(building, -1);
    AInteriorNetwork& network = building.GetInteriorNetworkForIndex(m_pData->m_cNetworkIndex);
    sm_oNextPathsRandVector.Clear();
    for (int i = 0; i < m_pData->m_cNumNextPaths; i++)
    {
        if (network.m_ppPaths[m_pData->m_acNextPaths[i]]->IsPathAvailable(building, unit, user))
        {
            sm_oNextPathsRandVector.Add(1);
        }
        else
        {
            sm_oNextPathsRandVector.Add(0);
        }
    }
    if (sm_oNextPathsRandVector.GetTotal() == 0)
    {
        ModifyNumUsers(building, 1);
        return false;
    }
    nextPath = network.m_ppPaths[m_pData->m_acNextPaths[sm_oNextPathsRandVector.f4c93f0()]];
    ModifyNumUsers(building, 1);
    return true;
}