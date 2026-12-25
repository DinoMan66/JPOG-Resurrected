// AMissionController: what kind of mission each one is, from its flags.
#include "AMissionController.h"

// Each test takes a mission number; a negative number asks about the mission
// being played, and there is none while the current mission is 0.

bool AMissionController::IsMissionEnabled(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_ENABLED) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_ENABLED) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionOpen(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_OPEN) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_OPEN) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionTutorial(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_TUTORIAL) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_TUTORIAL) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionAction(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_ACTION) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_ACTION) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionComplete(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_COMPLETE) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_COMPLETE) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionSiteB(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_SITEB) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_SITEB) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionRescue(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_RESCUE) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_RESCUE) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionAttack(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_ATTACK) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_ATTACK) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionMuster(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_MUSTER) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_MUSTER) != 0 ? true : false;
    }
    return result;
}

bool AMissionController::IsMissionSafari(int mission) const
{
    bool result = false;
    if (mission >= 0)
    {
        result = (m_puiMissionFlags[mission] & MISSIONFLAG_SAFARI) != 0 ? true : false;
    }
    else if (m_iMission > 0)
    {
        result = (m_puiMissionFlags[m_iMission] & MISSIONFLAG_SAFARI) != 0 ? true : false;
    }
    return result;
}
