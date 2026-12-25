// AMiniGameMsgHudElement: the HUD component that shows it.
#include "AMiniGameState.h"
#include "TGUIWidget.h"

void AMiniGameMsgHudElement::SetHudVisibility(AGUIGameHUD::HUDComponents components)
{
    SetEnabled((components & 0x20000) != 0);
}

Toshi::TObject* __stdcall AMiniGameMsgHudElement::CreateObject()
{
    return new AMiniGameMsgHudElement;
}

void AMiniGameMsgHudElement::ClearMessage()
{
    for (int i = 0; i < 4; i++)
    {
        m_apMessageLabels[i]->SetState(4, 0u);
    }
    m_bMessageChanged = true;
}
