// AVisShopComponent: loading.
#include "AVisShopComponent.h"
#include "ASaveData.h"

bool AVisShopComponent::Deserialise(ASaveData& data)
{
    AVisComponent::Deserialise(data);
    data.GetValue("CurrentSouvenirType", m_iCurrentSouvenirType, 0);
    data.GetValue("CurrentBonusType", m_iBonusState, 3);
    return true;
}
