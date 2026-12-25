// AVisComponent: construction.
#include "AVisComponent.h"
#include "TNewDelete.h"

AVisComponent::AVisComponent()
    : AUnitComponent(true)
    , m_iCapacity(0)
    , m_iPopulation(0)
    , m_iVisitorCost(0)
    , m_iVisitorFee(0)
    , m_iAttractionName(-1)
{
}
