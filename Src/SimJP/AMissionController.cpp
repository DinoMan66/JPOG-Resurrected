// AMissionController: runs the missions and their objectives.
#include "AMissionController.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMissionController)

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

int AMissionController::GetMissionIndex()
{
    return m_iMission;
}

bool AMissionController::IsMissionRunning()
{
    return m_iMission != 0;
}

bool AMissionController::IsPaused()
{
    return g_852e40 > 0;
}

AMissionController* AMissionController::GetInstance()
{
    return g_852e44;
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
        if (g_852e40 > 0)
        {
            g_852e40--;
        }
    }
    else
    {
        g_852e40++;
    }
}

bool AMissionController::IsWorldBuilderGame()
{
    bool result;
    if (m_iMission == 0)
    {
        result = true;
    }
    else if (IsMissionTutorial(m_iMission))
    {
        result = false;
    }
    else
    {
        result = !IsMissionAction(m_iMission);
    }
    return result;
}

bool AMissionController::IsMissionTutorial(int mission) const
{
    if (mission >= 0 && (m_puiMissionFlags[mission] & 4) != 0)
    {
        return true;
    }
    return false;
}

bool AMissionController::IsMissionAction(int mission) const
{
    if (mission >= 0 && (m_puiMissionFlags[mission] & 8) != 0)
    {
        return true;
    }
    return false;
}
