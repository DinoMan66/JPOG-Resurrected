// AHatcheryComponent: how many dinosaurs shall be made.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AHatcheryComponent.h"
#include "ADinoInfo.h"
#include "ALocale.h"
#include "AMessagePopupState.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Pays for the additional dinosaurs, as many as the player can afford, or gives the money of the others back
void AHatcheryComponent::ChangeNumberDemanded(int amount, bool charge, bool notify)
{
    if (amount == m_iNumberDemanded)
    {
        return;
    }
    if (charge)
    {
        const ADinoInfo* info = GetCurrentDinoInfo();
        APlayerInfo* playerInfo = AParkManager::GetPlayerInfo();
        int cost = info->GetProductionCost(false);
        int price = (amount - m_iNumberDemanded) * cost;
        if (price > 0)
        {
            int money = playerInfo->GetPlayerMoney();
            if (price > money)
            {
                if (notify)
                {
                    ASoundManager::GetInstance()->PlaySound(0x21E);
                    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
                    AMessagePopupState* popup = new AMessagePopupState(
                        locale->Get(0x801), ALocale::FormatTags(0x802), true,
                        static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                        static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
                    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
                }
                if (cost > money)
                {
                    return;
                }
                int number = money / cost;
                amount = m_iNumberDemanded + number;
                price = number * cost;
            }
            playerInfo->HaveCost(price, static_cast<APlayerInfo::MoneyType>(6));
            m_iDinoCostPaid += price;
        }
        else
        {
            RefundDinoCost(-price);
            price += m_iDinoCostPaid;
            if (price >= 0)
            {
                m_iDinoCostPaid = price;
            }
            else
            {
                m_iDinoCostPaid = 0;
            }
        }
    }
    m_iNumberDemanded = amount;
}
