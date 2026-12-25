// AParkStatusHudElement: the icon of the park state.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AParkStatusHudElement.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TSystem.h"

bool AParkStatusHudElement::Init()
{
    bool initialised = AHudElement::Init();
    f5ae610(Toshi::TCString("ParkStatusHUD"));
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    Toshi::TGUIInterface* guiInterface = AGUISystem::GetGUISystem()->GetGUIInterface().Get();
    m_apStateIcons[0] = 0;
    m_apStateIcons[1] = 0;
    m_apStateIcons[2] = 0;
    m_apStateIcons[3] = 0;
    m_apStateIcons[4] = guiInterface->FindTextureSection(pool->Get("ParkStatus_Emergency"));
    m_pStatusIcon = f5ae7f0()->FindNamedChild("StatusIcon");
    m_pStatusIcon->SetParameter(0, m_apStateIcons[0]);
    SetVisible(true);
    return initialised;
}
