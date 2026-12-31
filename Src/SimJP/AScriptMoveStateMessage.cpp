// AScriptMoveState: the message line of the HUD. The string's assignment is out of line in this function only.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AScriptMoveState.h"
#include "TLString.h"
#include "TSystem.h"

void AScriptMoveState::SetHUDMessage(const Toshi::TWString& message)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TLString text;
    text = locale->GetTemporary(message);
    m_oHUDState.SetStatusMessage(text);
}
