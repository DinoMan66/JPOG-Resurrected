// APlayerInfo: saving.
#include "APlayerInfo.h"
#include "ASaveData.h"

bool APlayerInfo::Serialise(ASaveData& data)
{
    data.PutValue("EntryFee", m_uiEntryFee);
    data.PutValue("PlayerMoney", m_iMoney);
    data.PutValue("LeftOverTaxCents", m_cLeftOverTaxCents);
    return true;
}
