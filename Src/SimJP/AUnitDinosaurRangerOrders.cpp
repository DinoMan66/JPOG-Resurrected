// AUnitDinosaur: orders for the rangers.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitDinosaur.h"
#include "ACreatureSteer.h"
#include "ADNAManager.h"
#include "ADialogClasses.h"
#include "ADinoList.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AServiceTarget.h"
#include "AStateClasses.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern int g_8c56ec;    // the priority of retiring a dinosaur
extern int g_8c56f0;    // the priority of healing a dinosaur
bool AUnitDinosaur::ExecuteOrder_Heal()
{
    // Neither the trait nor the text is used any more.
    GetTrait(0);
    Toshi::TLString message;
    AServiceTarget* target = new AServiceTarget(this, static_cast<AServiceTarget::TargetType>(10), g_8c56f0, 0);
    AParkManager::GetParkManager()->GetRangerControllerList()->AddServiceTargetWithDialog(target);
    return true;
}

bool AUnitDinosaur::ExecuteOrder_SpeciesInfo()
{
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new AModalDialogState(&ADinoSummaryDialog::m_sClass));
    static_cast<ADinoSummaryDialog*>(AGUISystem::GetGUISystem()->GetCachedGameDialog(&ADinoSummaryDialog::m_sClass))->SelectSpecies(AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(m_iDinoIndex));
    return true;
}

bool __stdcall AUnitDinosaur::OnRetireConfirmMsgBoxHandler(AUnitDinosaur* unit, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        ARootStateController::GetRootStateController()->GetCurrentGameState().RemoveSelf();
        AServiceTarget* target = new AServiceTarget(unit, static_cast<AServiceTarget::TargetType>(3), g_8c56ec, 0);
        AParkManager::GetParkManager()->GetRangerControllerList()->AddServiceTarget(target);
    }
    else if (event->m_eCommand == 0x13)
    {
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    }
    return true;
}
