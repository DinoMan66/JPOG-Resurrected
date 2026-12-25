// AFatalityHudElement (SimJP.exe)
#include "APopupHudClasses.h"
#include "TSystem.h"
#include "AParkManager.h"
#include "AGameController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ALocale.h"
#include "PPropertyValue.h"

extern AApplication g_oTheApp;

void AFatalityHudElement::Trigger()
{
}

void AFatalityHudElement::OnEndTrigger()
{
    APopupHudElement::OnEndTrigger();
    m_iMoneyCost = 0;
    m_iDeaths = 0;
    if (!AParkManager::GetParkManager()->m_bRecievedVisitorWarning)
    {
        g_oTheApp.GetRootTask()->GetGameController()->QueueGameEventPopup(static_cast<AGameController::GAME_EVENT_POPUP>(0), false);
    }
}

void AFatalityHudElement::AddFatalityData(int deaths, int moneyCost)
{
    m_iDeaths += deaths;
    m_iMoneyCost += moneyCost;
    ALocale::FormatMoney(m_iMoneyCost, m_pMoneyLabel->GetParameter(0).GetTLString().GetVolatileString());
    m_pCountLabel->GetParameter(0).GetTLString().GetVolatileString().Format(L"%i", m_iDeaths);
    f5ae7f0()->Layout(-1, -1);
    f5ae7f0()->Pack();
}
