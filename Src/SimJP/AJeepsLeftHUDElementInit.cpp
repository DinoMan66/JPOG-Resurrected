// AJeepsLeftHUDElement: the widgets of the jeep counter.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AJeepsLeftHUDElement.h"
#include "AGUISystem.h"
#include "TSystem.h"

bool AJeepsLeftHUDElement::Init()
{
    AHudElement::Init();
    f5ae610(Toshi::TCString("JeepsHUD"));
    Toshi::TGUIWidget* widget = f5ae7f0();
    SetPosition(f5ae8c0() - AGUISystem::SCREEN_MARGIN_RIGHT - GetWidth(), AGUISystem::SCREEN_MARGIN_TOP);
    Toshi::TCString name;
    for (int i = 0; i < 5; i++)
    {
        name.Format("Empty%d", i + 1);
        m_apEmptyIcons[i] = widget->FindNamedChild(Toshi::TSystem::GetCStringPool()->Get(name));
        m_apEmptyIcons[i]->SetState(4u, 0u);
        name.Format("Full%d", i + 1);
        m_apJeepIcons[i] = widget->FindNamedChild(Toshi::TSystem::GetCStringPool()->Get(name));
        m_apJeepIcons[i]->SetState(4u, 0u);
    }
    m_bDirty = true;
    return true;
}