// AStaffController: asking before a member of the staff is dismissed.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AStaffController.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "AUnitBuilding.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AMessagePopupState.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AStaffController::FireStaffButton(const PPropertyValue&)
{
    Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(Toshi::TSystem::GetLocale()->Get(0x100A), Toshi::TSystem::GetLocale()->Get(0x149F), false,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    m_oFireListener.Connect(&popup->m_oResponseEmitter, this, OnFireConfirm, 0);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    ASoundManager::GetInstance()->PlaySound(0x249);
}
