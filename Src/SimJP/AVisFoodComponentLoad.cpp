// AVisFoodComponent: loading.
#include "AVisFoodComponent.h"
#include "ASaveData.h"

bool AVisFoodComponent::Deserialise(ASaveData& data)
{
    AVisComponent::Deserialise(data);
    data.GetValue("CurrentFoodType", m_iCurrentFoodType);
    data.GetValue("CurrentBonusType", m_iBonusState, 3);
    return true;
}
