// ALiftAnimation: creation from the building's .ini entry.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ALiftAnimation.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

// A building with more than one lift numbers them: Lift1_up, Lift1_dn, ...
void ALiftAnimation::Create(AUnitBuilding& building, int index, const PProperties* properties)
{
    ABuildingAnimation::Create(building, index, properties);
    int number = 0;
    Toshi::TCString raiseName;
    Toshi::TCString lowerName;
    if (AUnitFactoryUnitType::GetUnitAttribute(number, Toshi::TSystem::GetCStringPool()->Get("Num"), properties) == true)
    {
        raiseName.Format("Lift%i_up", number);
        lowerName.Format("Lift%i_dn", number);
    }
    else
    {
        raiseName = "Lift_up";
        lowerName = "Lift_dn";
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_oRaiseAnimation = pool->Get(raiseName);
    m_oLowerAnimation = pool->Get(lowerName);
    AUnitFactoryUnitType::GetUnitAttribute(m_fCloseTime, Toshi::TSystem::GetCStringPool()->Get("LiftCloseTime"), properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fMoveTime, Toshi::TSystem::GetCStringPool()->Get("LiftMoveTime"), properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fArrivalDelay, Toshi::TSystem::GetCStringPool()->Get("LiftArrivalDelay"), properties);
    int maxUsers = 0;
    AUnitFactoryUnitType::GetUnitAttribute(maxUsers, Toshi::TSystem::GetCStringPool()->Get("MaxLiftUsers"), properties);
    if (maxUsers > 0 && maxUsers < 0xFF)
    {
        m_ucMaxUsers = static_cast<unsigned char>(maxUsers);
    }
}
