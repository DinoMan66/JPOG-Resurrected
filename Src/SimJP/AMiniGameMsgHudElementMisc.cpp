// AMiniGameMsgHudElement: small functions.
#include "AMiniGameState.h"

void AMiniGameMsgHudElement::SetLocalisedMessage(const Toshi::TLString& message, int line)
{
    m_apMessageLabels[line]->SetParameter(0, message);
    m_apMessageLabels[line]->SetState(4u, 4u);
    m_bMessageChanged = true;
}
