// AInteriorPath: a path that units follow inside a building.
#include "AInteriorPath.h"
#include "TAnimation.h"
#include "AUnitBuilding.h"
#include "ABuildingAnimation.h"
#include "ASaveData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AInteriorPath)

bool AInteriorPath::IsConnectedToLinkedBuilding()
{
    return (m_pData->m_usFlags & 0x10) != 0;
}

bool AInteriorPath::IsSmoothEnd()
{
    return (m_pData->m_usFlags & 0x1000) != 0;
}

bool AInteriorPath::IsSmoothStart()
{
    return (m_pData->m_usFlags & 0x800) != 0;
}

bool AInteriorPath::IsExitInEmergency()
{
    return (m_pData->m_usFlags & 0x200) != 0;
}

bool AInteriorPath::IsDieAtEnd()
{
    return (m_pData->m_usFlags & 0x80) != 0;
}

bool AInteriorPath::IsPathOnGround()
{
    return (m_pData->m_usFlags & 1) != 0;
}

bool AInteriorPath::DoesHaveAnimation()
{
    return m_pData->m_pAnimation != 0;
}

int AInteriorPath::GetEndBuildingExitIndex()
{
    return m_pData->m_cEndExitIndex;
}

bool AInteriorPath::IsAnyNextPaths()
{
    return m_pData->m_cNumNextPaths > 0;
}

float AInteriorPath::GetTimeToEnd(AUserData& user)
{
    return m_pData->m_pAnimation->GetLength() - user.m_fTime;
}

float AInteriorPath::GetTimeFromStart(AUserData& user)
{
    return user.m_fTime;
}

void AInteriorPath::UnitDequeue(AUnit& unit, AUserData& user)
{
}

void AInteriorPath::UnitEnqueue(AUnit& unit, AUserData& user)
{
}

void AInteriorPath::UnitExitedPath(AUnit& unit, AUserData& user)
{
}

void AInteriorPath::UnitEnteredPath(AUnit& unit, AUserData& user)
{
}

bool AInteriorPath::IsPathExitUnlocked(AUnit& unit, AUserData& user)
{
    return true;
}

bool AInteriorPath::IsPathEntryUnlocked(AUnit& unit, AUserData& user)
{
    return true;
}

bool AInteriorPath::IsPathAllowed(AUnit& unit, AUserData& user)
{
    return true;
}

void AInteriorPath::AUserData::SetSpecialState(int state)
{
    m_cSpecialState = (signed char)state;
}

int AInteriorPath::AUserData::GetSpecialState()
{
    return m_cSpecialState;
}

void AInteriorPath::AUserData::SetSpecialTime(float time)
{
    m_fSpecialTime = time;
}

void AInteriorPath::AUserData::IncreaseSpecialTime(float time)
{
    m_fSpecialTime += time;
}

bool AInteriorPath::AUserData::GetFlag(AInteriorPath::AUserData::Flag flag)
{
    return (m_ucFlags & flag) != 0;
}

void AInteriorPath::AUserData::ClearFlag(AInteriorPath::AUserData::Flag flag)
{
    m_ucFlags &= ~flag;
}

void AInteriorPath::AUserData::SetFlag(AInteriorPath::AUserData::Flag flag)
{
    m_ucFlags |= flag;
}

AInteriorPath* AInteriorPath::AUserData::GetCurrentPath()
{
    return m_pCurrentPath;
}

void AInteriorPath::AUserData::SetInitialPath(AInteriorPath* path)
{
    SetFlag((Flag)1);
    m_pCurrentPath = path;
}

float AInteriorPath::AUserData::GetSpecialTime()
{
    return m_fSpecialTime;
}

// The current path is saved as its network and path index in the building; PostDeserialiseLink turns them back into a pointer.
bool AInteriorPath::AUserData::Serialise(ASaveData& data, AUnitBuilding& building)
{
    m_cNetworkIndex = -1;
    m_cPathIndex = -1;
    AInteriorPath* path = m_pCurrentPath;
    if (path)
    {
        m_cNetworkIndex = path->GetNetworkIndex();
        m_cPathIndex = building.GetInteriorNetworkForIndex(path->GetNetworkIndex()).FindPathIndex(path);
    }
    data.PutValue("PathNetworkIndex", m_cNetworkIndex);
    data.PutValue("PathIndex", m_cPathIndex);
    data.PutValue("PathTime", m_fTime);
    data.PutValue("PathFlags", m_ucFlags);
    data.PutValue("PathSpecialTime", m_fSpecialTime);
    data.PutValue("PathSpecialState", m_cSpecialState);
    return true;
}

bool AInteriorPath::AUserData::Deserialise(ASaveData& data)
{
    data.GetValue("PathNetworkIndex", m_cNetworkIndex);
    data.GetValue("PathIndex", m_cPathIndex);
    data.GetValue("PathTime", m_fTime);
    data.GetValue("PathFlags", m_ucFlags);
    data.GetValue("PathSpecialTime", m_fSpecialTime);
    data.GetValue("PathSpecialState", m_cSpecialState);
    m_unk10 = 0;
    return true;
}

AInteriorNetworkNames::NetworkTypes AInteriorPath::GetNetworkType(AUnitBuilding& building)
{
    return building.GetInteriorNetworkForIndex(m_pData->m_cNetworkIndex).GetNetworkType();
}

int AInteriorPath::GetNetworkPathNumber(AUnitBuilding& building)
{
    return building.GetInteriorNetworkForIndex(m_pData->m_cNetworkIndex).FindPathIndex(this);
}

bool AInteriorPath::IsUserAtQueueHead(AUnit& unit)
{
    if (!m_pQueueUnit || !m_pQueueUnit->m_pUnit)
    {
        return false;
    }
    return &unit == m_pQueueUnit->m_pUnit;
}

// A path can share its user count with another path of its network; the count lives on the last
// path of that chain.
int AInteriorPath::GetNumUsers(AUnitBuilding& building)
{
    AInteriorPath* path = this;
    while (path->m_pData->m_cSharedPathIndex >= 0)
    {
        path = building.GetInteriorNetworkForIndex(path->m_pData->m_cNetworkIndex).m_ppPaths[path->m_pData->m_cSharedPathIndex];
    }
    return path->m_ucNumUsers;
}

bool AInteriorPath::IsPathNumUsersFull(AUnitBuilding& building)
{
    // a shared path counts its users in the path of the other building
    if (m_pData->m_cSharedPathIndex >= 0)
    {
        return building.GetInteriorNetworkForIndex(m_pData->m_cNetworkIndex).m_ppPaths[m_pData->m_cSharedPathIndex]->IsPathNumUsersFull(building);
    }
    unsigned char maxUsers = m_pData->m_ucMaxUsers;
    if (maxUsers != 0 && maxUsers <= m_ucNumUsers)
    {
        return true;
    }
    return false;
}

void AInteriorPath::ModifyNumUsers(AUnitBuilding& building, int change)
{
    AInteriorPath* path = this;
    while (path->m_pData->m_cSharedPathIndex >= 0)
    {
        path = building.GetInteriorNetworkForIndex(path->m_pData->m_cNetworkIndex).m_ppPaths[path->m_pData->m_cSharedPathIndex];
    }
    path->m_ucNumUsers += change;
}

// A path with a gating animation can only be entered or left when that animation lets the unit through
bool AInteriorPath::IsPathStartAnimationUnlocked(AUnitBuilding& building, AUnit& unit)
{
    if (m_pData->m_cAnimationIndex < 0)
    {
        return true;
    }
    return building.GetBuildingAnimation(m_pData->m_cAnimationIndex).CanPathUserEnter(unit, m_pData->m_cAnimationPathCode);
}

bool AInteriorPath::IsPathEndAnimationUnlocked(AUnitBuilding& building, AUnit& unit)
{
    if (m_pData->m_cAnimationIndex < 0)
    {
        return true;
    }
    return building.GetBuildingAnimation(m_pData->m_cAnimationIndex).CanPathUserExit(unit, m_pData->m_cAnimationPathCode);
}
