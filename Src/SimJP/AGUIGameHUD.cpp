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

// Switches the HUD to another set of components and lets the GUI system rebuild it
void AGUIGameHUD::SetHUD(HUDComponents components)
{
    if (components != m_eComponents) {
        m_eComponents = components;
        AGUISystem::GetGUISystem()->UpdateHUDComponents();
    }
}
