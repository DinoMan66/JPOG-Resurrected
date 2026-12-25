// AParkInfo: visitors that arrive, their thoughts and opening the park.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParkInfo.h"
#include "AApplication.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AGameController.h"
#include "AGameState.h"
#include "ADialogClasses.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "APlayerInfo.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AVisitorInterface.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

extern unsigned int g_8c54d0;       // the most visitors a park can hold
int __stdcall f5c56a0(float value);
void AParkInfo::ModifyParkStatus(const PPropertyValue& value)
{
    AParkManager::ParkState state = AParkManager::GetParkManager()->GetParkState();
    int numDinosaurs = AParkManager::GetDNAManager()->GetDinoList()->GetDinoPop();
    if (state == 0 && numDinosaurs == 0)
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x1009), locale->Get(0x2039), true,
            static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        ARootStateController::GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
    else
    {
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(7), static_cast<ASoundManager::VOICETYPE>(6));
        AParkManager::GetParkManager()->ToggleParkOpenClosed();
    }
}

void AParkInfo::NewVisitorArrival(float time)
{
    Toshi::TSystem::GetLocale();
    m_bHaveHadArrival = true;
    m_fNextArrivalTime = m_fHeliPeriod + time;
    int numVisitors = f5c56a0(m_fHeliLoading);
    if (m_uiVisitorPopulation + numVisitors > g_8c54d0)
    {
        numVisitors = g_8c54d0 - m_uiVisitorPopulation;
    }
    if (numVisitors > 0)
    {
        unsigned int entryFee = AParkManager::GetPlayerInfo()->GetEntryFee();
        if (m_oParkEntrances.IsEmpty() == true)
        {
            return;
        }
        AParkEntranceComponent* entrance = ChooseFreeParkEntrance();
        if (!entrance)
        {
            return;
        }
        entrance->InitiateArrival(numVisitors, entryFee);
    }
}
