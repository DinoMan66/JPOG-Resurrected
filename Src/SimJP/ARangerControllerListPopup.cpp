// ARangerControllerList: telling the player about the bad weather.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AParkManager.h"
#include "AApplication.h"
#include "AMessagePopupState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AWeatherManager.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

void ARangerControllerList::ShowBadWeatherDialog(Toshi::TEmitter<AMessagePopupState, AMessagePopupState::ResponseEvent>** emitter)
{
    int messageID = 0x2C4A;
    if (AParkManager::GetWeatherManager()->m_eCurrentWeather == 3)
    {
        messageID = 0x2C49;
    }
    AMessagePopupState* popup = new AMessagePopupState(Toshi::TSystem::GetLocale()->Get(0x2C48), Toshi::TSystem::GetLocale()->Get(messageID), emitter == 0,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    if (emitter)
    {
        *emitter = &popup->m_oResponseEmitter;
    }
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
}
