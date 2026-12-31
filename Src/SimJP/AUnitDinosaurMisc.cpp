// AUnitDinosaur: crowding by its own species.
#include "AUnitDinosaur.h"
#include "ADinoPerception.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "AModalDialogState.h"
#include "ADialogClasses.h"
#include "ADialogClasses.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

float AUnitDinosaur::GetSpeciesCrowding() const
{
    return m_pPerception->GetSpeciesCrowding(*this);
}

float AUnitDinosaur::GetAgeInYears() const
{
    return m_afVar[10] * AParkManager::OO_GAMEYEARS_TO_ACTUALSECONDS;
}

bool __stdcall AUnitDinosaur::OnVaccinationMsgBoxHandler(AUnitDinosaur* dinosaur, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x61)
    {
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(new AModalDialogState(&AResearchDialog::m_sClass));
        static_cast<AResearchDialog*>(static_cast<AModalDialogState&>(g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState()).GetDialog())->GotoCategory(static_cast<AResearchManager::Category>(4));
    }
    else if (event->m_eCommand == 4)
    {
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    }
    return true;
}

void AUnitDinosaur::SetSurroungTreeMag(float magnitude)
{
    m_unk2B0 = static_cast<unsigned char>(magnitude * 255.0f);
}
