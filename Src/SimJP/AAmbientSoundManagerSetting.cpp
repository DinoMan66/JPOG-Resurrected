// AAmbientSoundManager::ASoundSetting: the sounds of one kind of terrain and the chance of each.
#include "AAmbientSoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void AAmbientSoundManager::ASoundSetting::SetNumSounds(int count)
{
    m_iNumSounds = count;
    if (count > 0)
    {
        m_pSounds = new ASoundChance[count];
    }
}

void AAmbientSoundManager::ASoundSetting::SetSound(int index, const Toshi::TPCString& name, float chance)
{
    m_pSounds[index].m_iSample = g_oTheApp.GetRootTask()->GetSoundSystem()->FindSampleByEnumName(name);
    m_pSounds[index].m_fChance = chance;
}
