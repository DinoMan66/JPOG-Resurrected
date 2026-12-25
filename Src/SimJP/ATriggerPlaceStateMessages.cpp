// ATriggerPlaceState: the status message.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "TSystem.h"

void ATriggerPlaceState::SetHUDMessage(ATriggerPlaceState::PlaceState state, int index)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TLString message;
    switch (state)
    {
    case PLACESTATE_VIEW:
        {
            Toshi::TCString text;
            text.Format("MODE: View - TRIGGER: %i", index);
            message = locale->GetTemporary(Toshi::TWString(text));
        }
        break;
    case PLACESTATE_PLACE:
        {
            Toshi::TCString text;
            text.Format("MODE: Create - TRIGGER: %i", index);
            message = locale->GetTemporary(Toshi::TWString(text));
        }
        break;
    }
    m_oHUDState.SetStatusMessage(message);
}
