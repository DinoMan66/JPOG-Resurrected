// AUnitDinosaur: the answers to the bad weather question.
#include "AStateClasses.h"
#include "AUnitDinosaur.h"

bool AUnitDinosaur::OnBadWeatherMsgBoxHandler_Retire(AUnitDinosaur* unit, AMessagePopupState* state, AMessagePopupState::ResponseEvent*)
{
    state->RemoveSelf();
    unit->ShowRetireDialog();
    return false;
}

bool AUnitDinosaur::OnBadWeatherMsgBoxHandler_Vaccinate(AUnitDinosaur* unit, AMessagePopupState* state, AMessagePopupState::ResponseEvent*)
{
    state->RemoveSelf();
    unit->ShowVaccinationDialog();
    return false;
}
