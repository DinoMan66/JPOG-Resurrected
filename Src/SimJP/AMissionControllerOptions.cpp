// AMissionController's options: which missions the player has completed.
#include "AMissionController.h"
#include "AOptions.h"

// The mission flags are saved only once the list of missions has been loaded.
bool AMissionController::SerialiseOptions(AOptions& options)
{
    if (m_puiMissionFlags)
    {
        options.PutOption("NumOfMissions", m_iNumMissions);
        options.PutOption("MissionFlags", m_puiMissionFlags, m_iNumMissions);
    }
    return true;
}

bool AMissionController::DeserialiseOptions(AOptions& options)
{
    if (options.GetOption("NumOfMissions", m_iNumMissions) == true)
        options.GetOption("MissionFlags", m_puiMissionFlags, m_iNumMissions);
    return true;
}
