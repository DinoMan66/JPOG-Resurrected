// AGUIGameHUD (SimJP.exe)
#include "AGUISystem.h"

void AGUIGameHUD::OnDeactivate()
{
}

void AGUIGameHUD::AddToHUD(HUDComponents components)
{
    SetHUD(static_cast<HUDComponents>(m_eComponents | components));
}

void AGUIGameHUD::RemoveFromHUD(HUDComponents components)
{
    SetHUD(static_cast<HUDComponents>(m_eComponents & ~components));
}

void AGUIGameHUD::ToggleHUD(HUDComponents components)
{
    SetHUD(static_cast<HUDComponents>(m_eComponents ^ components));
}

AGUIGameHUD::HUDComponents AGUIGameHUD::GetHUD()
{
    return m_eComponents;
}

Toshi::TLString AGUIGameHUD::GetHintMessage()
{
    return m_oHintMessage;
}
