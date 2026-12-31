// AFossilHuntManager: construction. The original calls the assignment and the destructor of the texts out of line here.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AFossilHuntManager.h"
#include "TLString.h"
#include "TSystem.h"

AFossilHuntManager::AFossilHuntManager()
    : m_iMaxTeams(g_8c5570),
      m_iAllocatedTeams(0),
      m_iMaxDinos(-1),
      m_iBaseCRPLevel(1),
      m_fBaseDigTime(1.0f),
      m_bAlwaysHave5Star(false)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_aoTeamStatus[0] = locale->Get(0x3800);
    m_aoTeamStatus[1] = locale->Get(0x3801);
    m_aoTeamStatus[2] = locale->Get(0x3802);
    m_aoTeamStatus[3] = locale->Get(0x3803);
    m_aoTeamStatus[4] = locale->Get(0x3804);
}
