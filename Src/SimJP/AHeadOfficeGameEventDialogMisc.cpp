// AHeadOfficeGameEventDialog: small functions.
#include "ADialogClasses.h"
#include "ASoundManager.h"
#include "AMusicManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AHeadOfficeGameEventDialog::ActivateSoundEvent()
{
    if (m_eEventType == 0)
    {
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1E8);
    }
    else if (m_eEventType == 1)
    {
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1E6);
    }
    else if (m_eEventType == 2)
    {
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1EB);
        AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(0x18), 0);
    }
    else if (m_eEventType == 3)
    {
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1E7);
        AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(0xC), 0);
    }
    else if (m_eEventType == 4)
    {
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1EA);
    }
}
