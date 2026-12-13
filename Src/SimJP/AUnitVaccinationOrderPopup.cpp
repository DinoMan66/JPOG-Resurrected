// AUnitVaccinationOrderPopup: the popup to order a vaccination.
#include "AUnitVaccinationOrderPopup.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitVaccinationOrderPopup)

bool AUnitVaccinationOrderPopup::OnScreenFocusChange(Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    return true;
}

AUnitVaccinationOrderPopup::_AVaccineInfo& AUnitVaccinationOrderPopup::GetVaccineInfoAt(int index)
{
    return *m_apVaccineInfos[index];
}

bool __stdcall AUnitVaccinationOrderPopup::OnScreenFocusChangeHandler(AUnitVaccinationOrderPopup* self, Toshi::TGUIScreen* sender, Toshi::TGUIFocusChangeEvent* event)
{
    return self->OnScreenFocusChange(sender, event);
}

bool __stdcall AUnitVaccinationOrderPopup::OnVaccinateButtonEvent(AUnitVaccinationOrderPopup* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    return self->OnVaccinateButtonEvent(sender, event);
}

bool __stdcall AUnitVaccinationOrderPopup::OnActionEvent(AUnitVaccinationOrderPopup* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    return self->OnActionEvent(sender, event);
}

bool AUnitVaccinationOrderPopup::EnableSpeciesButton() const
{
    bool hasSpecies = m_unk100 >= 0;
    bool hasVaccines = m_unk110 > 0;
    return hasSpecies && hasVaccines;
}
