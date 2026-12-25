// AVisFoodComponent: saving.
#include "AVisFoodComponent.h"
#include "ASaveData.h"

bool AVisFoodComponent::Serialise(ASaveData& data)
{
    AVisComponent::Serialise(data);
    data.PutValue("CurrentFoodType", m_iCurrentFoodType);
    data.PutValue("CurrentBonusType", m_iBonusState);
    return true;
}
