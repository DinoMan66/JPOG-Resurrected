// AMiniGameMsgHudElement: the widgets of the message box.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMiniGameState.h"
#include "AGUISystem.h"
#include "TSystem.h"

bool AMiniGameMsgHudElement::Init()
{
    AHudElement::Init();
    f5ae610(Toshi::TCString("MiniGameMsgHUD"));
    Toshi::TGUIWidget* widget = f5ae7f0();
    SetPosition(f5ae8c0() - AGUISystem::SCREEN_MARGIN_RIGHT - GetWidth(), AGUISystem::SCREEN_MARGIN_TOP);
    Toshi::TCString name;
    for (int i = 0; i < 4; i++)
    {
        name.Format("MessageLine%d", i + 1);
        m_apMessageLabels[i] = widget->FindNamedChild(Toshi::TSystem::GetCStringPool()->Get(name));
        m_apMessageLabels[i]->SetState(4u, 0u);
        m_apMessageLabels[i]->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    }
    m_bMessageChanged = true;
    widget->Pack();
    widget->Layout(-1, -1);
    return true;
}