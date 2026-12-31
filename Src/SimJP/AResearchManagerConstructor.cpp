// AResearchManager: construction and destruction.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AResearchManager.h"
#include "AResearchItem.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern const char* const g_840f40[7];       // the categories: "Undefined", "Visitors", "Vehicles", "Genetics", "Vaccines", "Serums", "Weapons"

AResearchManager::AResearchManager()
    : m_oCompletionEmitter(this),
      m_oNewResearchEmitter(this),
      m_oRequirementTypes(10),
      m_oEffectTypes(10),
      m_pCurrentResearch(0),
      m_fCurrentStart(0.0f),
      m_fCurrentCompletion(0.0f),
      m_fResearchRate(0.0f),
      m_iMinTeamSize(1),
      m_iMaxTeamSize(8),
      m_iTeamSize(0)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    for (int i = 0; i < 7; i++)
    {
        m_aCategoryNames[i] = pool->Get(g_840f40[i]);
        m_aCategoryHelp[i] = locale->Get(0x101f + i);
    }
    SetTeamSize(1);
}

AResearchManager::~AResearchManager()
{
}
