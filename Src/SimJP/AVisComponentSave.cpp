// AVisComponent: saving.
#include "AVisComponent.h"
#include "ASaveData.h"

bool AVisComponent::Serialise(ASaveData& data)
{
    data.PutValue("VisitorCapacity", m_iCapacity);
    data.PutValue("VisitorCost", m_iVisitorCost);
    data.PutValue("VisitorFee", m_iVisitorFee);
    data.PutValue("AttractionName", m_iAttractionName);
    return true;
}
