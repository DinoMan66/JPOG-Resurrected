// APlayerInfo: the player's money and entry fee.
#include "TMath.h"
#include "AMission.h"
#include "AParkInfo.h"
#include "APlayerInfo.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGameController.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APlayerInfo)

Toshi::TEmitter<APlayerInfo, APlayerInfo::MoneyPreviewEvent>& APlayerInfo::GetMoneyPreviewEmitter()
{
    return m_oMoneyPreviewEmitter;
}

Toshi::TEmitter<APlayerInfo, APlayerInfo::MoneyChangeEvent>& APlayerInfo::GetMoneyChangeEmitter()
{
    return m_oMoneyChangeEmitter;
}

unsigned int APlayerInfo::GetMaxEntryFee() const
{
    return g_8c54c4;
}

void APlayerInfo::Update(float deltaTime)
{
    m_unk10 = 0;
}

void APlayerInfo::Create()
{
    SetInitialMoney();
}

bool APlayerInfo::IsMoneyTypeExpense(APlayerInfo::MoneyType type)
{
    if (type > 4 && type < 10)
    {
        return true;
    }
    return false;
}

bool APlayerInfo::IsMoneyTypeIncome(APlayerInfo::MoneyType type)
{
    if (type > 0 && type < 4)
    {
        return true;
    }
    return false;
}

void APlayerInfo::SetEntryFee(unsigned int fee)
{
    m_uiEntryFee = fee;
    g_850048->UpdateThroughput();
}

void APlayerInfo::ModifyEntryFee(int amount)
{
    int fee = m_uiEntryFee + amount;
    Toshi::TMath::Clip(fee, 0, g_8c54c4);
    m_uiEntryFee = fee;
    g_850048->UpdateThroughput();
}

bool APlayerInfo::CanCost(int cost, MoneyType type)
{
    // with money disabled (game system 2) everything can be paid for
    if (g_oApplication.GetRootTask()->GetGameController()->AreGameSystemsDisabled(2))
    {
        return true;
    }
    if (type == 6 || type == 7 || type == 8)
    {
        if (m_iMoney - cost < 0)
        {
            return false;
        }
        return true;
    }
    if (type == 5 || type == 9)
    {
        return true;
    }
    return false;
}

void APlayerInfo::SetMoneySystemEnabled(bool enabled)
{
    m_bMoneySystemEnabled = enabled;
    MoneyChangeEvent event(m_iMoney, 0, enabled);
    m_oMoneyChangeEmitter.Throw(event);
}
