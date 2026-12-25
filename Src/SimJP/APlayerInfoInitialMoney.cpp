// APlayerInfo: a function that another member calls out of line.
#include "APlayerInfo.h"
#include "AParkManager.h"
#include "AParkStatistics.h"
#include "TNewDelete.h"

void APlayerInfo::SetInitialMoney(int money)
{
    m_iMoney = money;
    AParkManager::GetParkStats()->SetStatistic(static_cast<AParkStatistics::StatisticType>(0x1A), static_cast<float>(money));
    MoneyChangeEvent event(m_iMoney, 0, m_bMoneySystemEnabled);
    m_oMoneyChangeEmitter.Throw(event);
}
