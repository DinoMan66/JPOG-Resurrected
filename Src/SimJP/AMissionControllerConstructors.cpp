// AMissionController: constructor and destructor.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMissionController.h"
#include "AMission.h"
#include "AMissionFnMap.h"
#include "TNewDelete.h"

AMissionController::AMissionController()
    : m_iMission(0),
      m_iNumMissions(0),
      m_pMissions(0),
      m_iNumObjectives(0),
      m_pObjectives(0),
      m_puiMissionFlags(0),
      m_aUnlockedGrounds(10),
      m_bRestart(false),
      m_iNextTrack(1),
      m_fTrackWait(0.0f),
      m_bFirstTrackPlayed(false)
{
    s_pInstance = this;
}

AMissionController::~AMissionController()
{
    Toshi::TMemory::TestMemIntegrity(0);
    delete[] m_pObjectives;
    m_pObjectives = 0;
    delete[] m_puiMissionFlags;
    m_puiMissionFlags = 0;
    delete[] m_pMissions;
    m_pMissions = 0;
    Toshi::TMemory::TestMemIntegrity(0);
}
