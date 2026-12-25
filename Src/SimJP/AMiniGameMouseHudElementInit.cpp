// AMiniGameMouseHudElement: the commands of the two mouse buttons.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMiniGameState.h"
#include "AGUICommands.h"
#include "AGUISystem.h"
#include "TSystem.h"

bool AMiniGameMouseHudElement::Init()
{
    AHudElement::Init();
    f5ae610(Toshi::TCString("MiniGameMouseContextHUD"));
    Toshi::TGUIWidget* widget = f5ae7f0();
    SetPosition(AGUISystem::SCREEN_MARGIN_LEFT, f5ae8a0() - AGUISystem::SCREEN_MARGIN_BOTTOM - widget->GetHeight());
    Toshi::TCString name;
    m_apContexts[0] = widget->FindNamedChild(Toshi::TSystem::GetCStringPool()->Get("LeftButtonContext"));
    m_apContexts[1] = widget->FindNamedChild(Toshi::TSystem::GetCStringPool()->Get("RightButtonContext"));
    for (int i = 0; i < 2; i++)
    {
        m_apContexts[i]->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    }
    return true;
}

void AMiniGameMouseHudElement::SetContextCommand(AMiniGameMouseHudElement::Button button, AGUICommands::eSimJPCommandEnum command)
{
    m_apContexts[button]->SetParameter(0, AGUICommands::GetCommandString(command));
    m_apContexts[button]->SetState(4u, 4u);
}
