// AHeadOfficeGameEventDialog: small functions.
#include "ADialogClasses.h"
#include "ASoundManager.h"
#include "AMusicManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AHeadOfficeGameEventDialog::ActivateSoundEvent()
{
    switch (m_eEventType)
    {
    case 0:
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1E8);
        break;
    case 1:
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1E6);
        break;
    case 2:
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1EB);
        AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(0x18), 0);
        break;
    case 3:
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1E7);
        AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(0xC), 0);
        break;
    case 4:
        m_iSoundChannel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1EA);
        break;
    }
}
