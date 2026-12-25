// AVisShopComponent: saving.
#include "AVisShopComponent.h"
#include "ASaveData.h"

bool AVisShopComponent::Serialise(ASaveData& data)
{
    AVisComponent::Serialise(data);
    data.PutValue("CurrentSouvenirType", m_iCurrentSouvenirType);
    data.PutValue("CurrentBonusType", m_iBonusState);
    return true;
}
