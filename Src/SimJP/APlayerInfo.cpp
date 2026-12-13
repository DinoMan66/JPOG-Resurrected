// APlayerInfo: the player's money and entry fee.
#include "AMission.h"
#include "AParkInfo.h"
#include "APlayerInfo.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APlayerInfo)

Toshi::TEmitter<APlayerInfo, APlayerInfo::MoneyPreviewEvent>& APlayerInfo::GetMoneyPreviewEmitter()
{
    return m_oMoneyPreviewEmitter;
}

Toshi::TEmitter<APlayerInfo, APlayerInfo::MoneyChangeEvent>& APlayerInfo::GetMoneyChangeEmitter()
{
    return m_oMoneyChangeEmitter;
}

int APlayerInfo::GetPlayerMoney() const
{
    return m_iMoney;
}

unsigned int APlayerInfo::GetEntryFee() const
{
    return m_uiEntryFee;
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
    f5d6020();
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

int APlayerInfo::MoneyPreviewEvent::GetPreviewValue()
{
    return m_iPreviewValue;
}

APlayerInfo::MoneyChangeEvent& APlayerInfo::MoneyChangeEvent::operator=(const MoneyChangeEvent& other)
{
    m_unk00 = other.m_unk00;
    m_unk04 = other.m_unk04;
    m_unk08 = other.m_unk08;
    return *this;
}

void APlayerInfo::SetEntryFee(unsigned int fee)
{
    m_uiEntryFee = fee;
    g_850048->UpdateThroughput();
}

void APlayerInfo::ModifyEntryFee(int amount)
{
    int fee = m_uiEntryFee + amount;
    m_uiEntryFee = fee < 0 ? 0 : (fee > (int)g_8c54c4 ? (int)g_8c54c4 : fee);
    g_850048->UpdateThroughput();
}

bool APlayerInfo::MoneyPreviewEvent::CanAfford()
{
    return m_bCanAfford;
}

Toshi::TLString APlayerInfo::MoneyPreviewEvent::GetDescription()
{
    return m_oDescription;
}
