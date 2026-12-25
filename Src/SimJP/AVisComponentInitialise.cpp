// AVisComponent: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisComponent.h"
#include "AVisData.h"
#include "AUnitFactoryUnitType.h"

void AVisComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    int namedAttraction = 0;
    if (AUnitFactoryUnitType::GetUnitAttribute(namedAttraction, "NamedAttraction", properties) && namedAttraction > 0)
    {
        GetVisData()->InitialiseNames(unit);
        m_iAttractionName = 3;
    }
    m_iCapacity = GetVisData()->GetInitialVisitorCapacity();
    m_iVisitorFee = GetVisData()->GetInitialVisitorFee();
}
