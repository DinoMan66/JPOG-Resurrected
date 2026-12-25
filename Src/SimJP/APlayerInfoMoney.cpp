// APlayerInfo: the money of the player and its events.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "APlayerInfo.h"
#include "ASaveData.h"
#include "AParkManager.h"
#include "AParkStatistics.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern int g_8c54dc;

extern int g_8c54e0;

bool APlayerInfo::Deserialise(ASaveData& data)
{
    data.GetValue("EntryFee", m_uiEntryFee);
    data.GetValue("PlayerMoney", m_iMoney);
    data.GetValue("LeftOverTaxCents", m_cLeftOverTaxCents);
    MoneyChangeEvent event(m_iMoney, 0, m_bMoneySystemEnabled);
    m_oMoneyChangeEmitter.Throw(event);
    return true;
}

void APlayerInfo::SetInitialMoney()
{
    int money;
    if (g_oTheApp.GetRootTask()->IsCheatMode())
    {
        money = g_8c54e0;
    }
    else
    {
        money = g_8c54dc;
    }
    SetInitialMoney(money);
}

bool APlayerInfo::SetMoneyPreview(int cost, MoneyType type, const Toshi::TLString& description)
{
    if (!m_bMoneySystemEnabled)
    {
        return true;
    }
    bool canAfford = CanCost(cost, type);
    MoneyPreviewEvent event(true, cost, canAfford, description);
    m_oMoneyPreviewEmitter.Throw(event);
    return canAfford;
}

void APlayerInfo::ClearMoneyPreview()
{
    if (!m_bMoneySystemEnabled)
    {
        return;
    }
    MoneyPreviewEvent event(false, 0, false, Toshi::TLString());
    m_oMoneyPreviewEmitter.Throw(event);
}

void APlayerInfo::CheatGiveMoney(int money)
{
    m_iMoney += money;
    MoneyChangeEvent event(m_iMoney, 0, m_bMoneySystemEnabled);
    m_oMoneyChangeEmitter.Throw(event);
}

void APlayerInfo::CheatHalveMoney()
{
    m_iMoney /= 2;
    MoneyChangeEvent event(m_iMoney, 0, m_bMoneySystemEnabled);
    m_oMoneyChangeEmitter.Throw(event);
}
