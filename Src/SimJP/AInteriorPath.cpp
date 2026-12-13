// AInteriorPath: a path that units follow inside a building.
#include "AInteriorPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AInteriorPath)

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

int AInteriorPath::GetNetworkIndex()
{
    return m_pData->m_cNetworkIndex;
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
    return m_pData->m_pAnimation->m_fDuration - user.m_fTime;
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

float AInteriorPath::AUserData::GetTime()
{
    return m_fTime;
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
