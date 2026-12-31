// AUnitDinosaur: construction. In a file of its own: the original calls the constructors of the members out of line.
#include "AUnitDinosaur.h"

AUnitDinosaur::AUnitDinosaur()
    : m_fMaxSize(0.0f),
      m_cDNA(0),
      m_iDinoIndex(-1),
      m_uiUnitCountIdentifier(0),
      m_unk220(2),
      m_unk224(1.0f),
      m_unk228(1.0f),
      m_ucDinoFlags(0),
      m_uiDisease(0),
      m_fSeverity(0.0f),
      m_fKillExpScore(0.0f),
      m_iKillCount(0),
      m_uiKillCause(0),
      m_fHealthFlashTime(0.0f),
      m_fUnk268(0.0f),
      m_uiCurrentSerum(0),
      m_fSerumEndTime(0.0f),
      m_fRampageTime(0.0f),
      m_fRampageRate(1.0f),
      m_unk2B0(0)
{
    for (int i = 0; i < 7; i++)
    {
        m_afVaccinationEndTime[i] = 0.0f;
    }
}
