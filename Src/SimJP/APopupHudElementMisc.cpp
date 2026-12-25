// APopupHudElement: a warning that comes up for a few seconds.
#include "APopupHudClasses.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TCString.h"

void APopupHudElement::OnTrigger(float duration)
{
    SetVisible(true);
    m_fTimeLeft = duration;
    if (m_iSound != -1)
    {
        g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound(m_iSound, 0, 1.0f);
    }
}

void APopupHudElement::OnEndTrigger()
{
    SetVisible(false);
}

void APopupHudElement::ForceStopTrigger()
{
    m_fTimeLeft = 0.0f;
    Imp_Update(0.0f);
}

void APopupHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x1) != 0);
}

bool APopupHudElement::Init()
{
    bool initialised = AHudElement::Init();
    f5ae610(Toshi::TCString(m_szWidgetName));
    SetPosition(f5ae8c0() - AGUISystem::SCREEN_MARGIN_RIGHT - GetWidth(), AGUISystem::SCREEN_MARGIN_TOP + 40);
    SetVisible(false);
    return initialised;
}
