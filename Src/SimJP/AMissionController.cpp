// AMissionController: runs the missions and their objectives.
#include "AMissionController.h"
#include "TNewDelete.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMissionController)

void AMissionController::OnActivate()
{
}

void AMissionController::OnDeactivate()
{
}

bool AMissionController::IsSerialiseable()
{
    return true;
}

void AMissionController::OpenAllMissions()
{
    for (int i = 0; i < m_iNumMissions; i++)
    {
        m_puiMissionFlags[i] |= 2;
    }
}

bool AMissionController::RestartCurrentMission()
{
    m_bRestart = true;
    return true;
}

bool AMissionController::PauseCurrentMission()
{
    return true;
}

bool AMissionController::IsObjectiveComplete(int objective) const
{
    bool complete = false;
    if (m_pObjectives != 0)
    {
        complete = m_pObjectives[objective].m_bComplete;
    }
    return complete;
}

void AMissionController::SetObjectiveStatus(int objective, bool complete)
{
    if (m_pObjectives != 0)
    {
        m_pObjectives[objective].m_bComplete = complete;
    }
}

int AMissionController::GetObjectiveCount() const
{
    return m_iNumObjectives;
}

void AMissionController::SetMissionOpen(int mission)
{
    m_puiMissionFlags[mission] |= 2;
}

Toshi::TLString AMissionController::GetCurMissionFailureMsg() const
{
    return m_strFailureMsg;
}

Toshi::TLString AMissionController::GetCurMissionVictoryMsg() const
{
    return m_strVictoryMsg;
}

Toshi::TLString AMissionController::GetCurMissionIntroMsg() const
{
    return m_strIntroMsg;
}

void AMissionController::SetMissionFlags(int mission, unsigned int flags)
{
    if (mission < m_iNumMissions)
    {
        m_puiMissionFlags[mission] = flags;
    }
}

unsigned int AMissionController::GetMissionFlags(int mission) const
{
    unsigned int flags = 0;
    if (mission < m_iNumMissions)
    {
        flags = m_puiMissionFlags[mission];
    }
    return flags;
}

const Toshi::TLString& AMissionController::GetCurMissionName() const
{
    return m_pMissions[m_iMission].m_strName;
}

const Toshi::TLString& AMissionController::GetMissionDescription(int mission) const
{
    return m_pMissions[mission].m_strDescription;
}

const Toshi::TLString& AMissionController::GetMissionName(int mission) const
{
    return m_pMissions[mission].m_strName;
}

int AMissionController::GetNumMissions() const
{
    return m_iNumMissions;
}

void AMissionController::Pause(bool pause)
{
    if (pause != true)
    {
        if (s_iPauseCount > 0)
        {
            s_iPauseCount--;
        }
    }
    else
    {
        s_iPauseCount++;
    }
}

Toshi::TPCString AMissionController::FindObjectiveTip(int index)
{
    Toshi::TCString name("Mission_");
    name.Concat(m_pMissions[m_iMission].m_sFileName.Mid(0, m_pMissions[m_iMission].m_sFileName.Length() - 4), -1);
    name.Concat("_OT", -1);
    Toshi::TCString tip;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    tip.Format("%s%d_1", name.GetString(0), index + 1);
    if (!pool->IsPresent(tip))
    {
        tip.Format("%s%d", name.GetString(0), index + 1);
    }
    return pool->Get(tip);
}

// The name of an objective in the string pool: the file name of the mission without its extension and the number
Toshi::TPCString AMissionController::FindObjectiveName(int index)
{
    Toshi::TCString mission = "Mission_";
    mission.Concat(m_pMissions[m_iMission].m_sFileName.Mid(0, m_pMissions[m_iMission].m_sFileName.Length() - 4), -1);
    mission.Concat("_O", -1);
    Toshi::TCString name;
    name.Format("%s%d", mission.GetString(0), index + 1);
    return Toshi::TSystem::GetCStringPool()->Get(name);
}
