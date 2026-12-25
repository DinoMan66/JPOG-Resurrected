// ADiseaseManager: finding the icons of the diseases.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADiseaseManager.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TSystem.h"

bool ADiseaseManager::Create()
{
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (int i = 0; i < 7; i++)
    {
        m_apIconTextures[i] = gui->FindTextureSection(pool->Get(m_aoIconName[i]));
    }
    return true;
}
