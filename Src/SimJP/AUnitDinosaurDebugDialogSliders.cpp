// AUnitDinosaurDebugDialog: the sliders change the dinosaur's values.
#include "ADialogClasses.h"
#include "AActiveUnit.h"
#include "AUnitManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "ADefaultState.h"
#include "TGUIValueChangeEvent.h"

AUnitDinosaurDebugDialog::~AUnitDinosaurDebugDialog()
{
}

bool AUnitDinosaurDebugDialog::OnEnergyValueChange(AUnitDinosaurDebugDialog* dialog, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AUnit* unit = dialog->m_pAttachedUnit->m_pUnit;
    unit->SetVar(5, event->m_oValue.GetFloat());
    return true;
}

bool AUnitDinosaurDebugDialog::OnHungerValueChange(AUnitDinosaurDebugDialog* dialog, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AUnit* unit = dialog->m_pAttachedUnit->GetUnit();
    unit->SetVar(0, -event->m_oValue.GetFloat() + 1.0f);
    return true;
}

bool AUnitDinosaurDebugDialog::OnThirstValueChange(AUnitDinosaurDebugDialog* dialog, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AUnit* unit = dialog->m_pAttachedUnit->GetUnit();
    unit->SetVar(1, -event->m_oValue.GetFloat() + 1.0f);
    return true;
}

bool AUnitDinosaurDebugDialog::OnWasteValueChange(AUnitDinosaurDebugDialog* dialog, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AUnit* unit = dialog->m_pAttachedUnit->m_pUnit;
    unit->SetVar(2, event->m_oValue.GetFloat());
    return true;
}

bool AUnitDinosaurDebugDialog::OnFatigueValueChange(AUnitDinosaurDebugDialog* dialog, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AUnit* unit = dialog->m_pAttachedUnit->m_pUnit;
    unit->SetVar(3, event->m_oValue.GetFloat());
    return true;
}

bool AUnitDinosaurDebugDialog::OnSocialiseValueChange(AUnitDinosaurDebugDialog* dialog, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AUnit* unit = dialog->m_pAttachedUnit->m_pUnit;
    unit->SetVar(6, event->m_oValue.GetFloat());
    return true;
}

bool AUnitDinosaurDebugDialog::OnStressValueChange(AUnitDinosaurDebugDialog* dialog, PGUISliderBar*, Toshi::TGUIValueChangeEvent* event)
{
    AUnit* unit = dialog->m_pAttachedUnit->m_pUnit;
    unit->SetVar(7, event->m_oValue.GetFloat());
    return true;
}

bool AUnitDinosaurDebugDialog::OnDeleteAction(AUnitDinosaurDebugDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    AUnit* unit = dialog->m_pAttachedUnit->m_pUnit;
    AUnitManager::GetUnitManager()->DestroyUnit(unit);
    g_oApplication.GetRootTask()->GetRootStateController()->ReturnToState(ADefaultState::m_sClass);
    return true;
}
