// AUnitVaccinationOrderPopup: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AUnitVaccinationOrderPopup.h"
#include "TNewDelete.h"

bool __stdcall AUnitVaccinationOrderPopup::OnScreenFocusChangeHandler(AUnitVaccinationOrderPopup* self, Toshi::TGUIScreen* sender, Toshi::TGUIFocusChangeEvent* event)
{
    return self->OnScreenFocusChange(sender, event);
}
