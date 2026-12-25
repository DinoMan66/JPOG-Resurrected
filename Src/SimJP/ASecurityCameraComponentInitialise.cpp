// ASecurityCameraComponent: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASecurityCameraComponent.h"
#include "ASteer.h"
#include "AAnimatableObject.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "TMath.h"

void ASecurityCameraComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    AAnimatableObject* animatable = static_cast<AVisibleUnit*>(m_pOwner->m_pUnit)->GetAnimatableObject();
    Toshi::TPCString locatorName;
    if (AUnitFactoryUnitType::GetUnitAttribute(locatorName, "LocatorName", properties))
    {
        m_pLocator = animatable->GetLocatorSet()->GetLocator(locatorName.GetCString());
        m_pLocator->GetForwardX(m_oLocatorForward);
    }
    AUnitFactoryUnitType::GetUnitAttribute(m_fMinMailTime, "MailInterval", properties);
    if (AUnitFactoryUnitType::GetUnitAttribute(m_fVisionRange, "VisionRange", properties))
    {
        m_fVisionRangeSquared = m_fVisionRange * m_fVisionRange;
    }
    if (AUnitFactoryUnitType::GetUnitAttribute(m_fMaxCameraRange, "MaxTurnAngle", properties))
    {
        m_fMaxCameraRange = Toshi::TMath::PI / 180.0f * m_fMaxCameraRange;
    }
    else
    {
        m_fMaxCameraRange = 0.0f;
    }
    AUnitFactoryUnitType::GetUnitAttribute(m_fFollowTargetRange, "FollowTargetRange", properties);
    Toshi::TVector3 facing;
    GetOwnerBuilding()->GetSteer().GetFacingDir(facing);
    m_oFacing.SetXZFromVector3(facing);
}
