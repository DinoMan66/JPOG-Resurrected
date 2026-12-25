// AVisBalloonComponent: laying the path of a new balloon.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisBalloonComponent.h"
#include "TNewDelete.h"
#include "AUnit.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AMessagePopupState.h"
#include "TSystem.h"
#include "PPropertyValue.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AVisBalloonComponent::RunPostCreatedGameState()
{
    PPropertyValue value;
    CreatePath(value);
    AMessagePopupState* popup = new AMessagePopupState(Toshi::TLString(), Toshi::TSystem::GetLocale()->Get(0x1471), true,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
}
