// ACommonBuildingData: the values of the unit type.
#include "ACommonBuildingData.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "PPropertyName.h"
#include "TSystem.h"

void ACommonBuildingData::Initialise(const PProperties* properties)
{
    AUnitStaticData::Initialise(properties);
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sBuilding = pool->Get("Building");
    static Toshi::TPCString s_sCapacity = pool->Get("Capacity");
    static Toshi::TPCString s_sMaxCapacity = pool->Get("MaxCapacity");
    static Toshi::TPCString s_sCrowdingEffect = pool->Get("CrowdingEffect");
    static Toshi::TPCString s_sCowerCapacity = pool->Get("CowerCapacity");
    static Toshi::TPCString s_sStaffAnimNum = pool->Get("StaffAnimNum");
    static Toshi::TPCString s_sStaffAnimPlayNormal = pool->Get("StaffAnimPlayNormal");
    static Toshi::TPCString s_sStaffAnimPlayCower = pool->Get("StaffAnimPlayCower");
    static Toshi::TPCString s_sTraits = pool->Get("Traits");
    static Toshi::TPCString s_sHealth = pool->Get("Health");
    static Toshi::TPCString s_sDelayedThroughput = pool->Get("DelayedThroughput");
    const PProperties* building = AUnitFactoryUnitType::GetSubSection(s_sBuilding, properties);
    if (building)
    {
        AUnitFactoryUnitType::GetUnitAttribute(m_iCapacity, s_sCapacity, building);
        AUnitFactoryUnitType::GetUnitAttribute(m_iCapacity, s_sMaxCapacity, building);
        AUnitFactoryUnitType::GetUnitAttribute(m_fCrowdingEffect, s_sCrowdingEffect, building);
        AUnitFactoryUnitType::GetUnitAttribute(m_iCowerCapacity, s_sCowerCapacity, building);
        int delayed = 0;
        AUnitFactoryUnitType::GetUnitAttribute(delayed, s_sDelayedThroughput, building);
        if (delayed > 0)
        {
            m_bDelayedThroughput = true;
        }
    }
    AUnitFactoryUnitType::GetUnitAttribute(m_iStaffAnimNum, s_sStaffAnimNum, building);
    AUnitFactoryUnitType::GetUnitAttribute(m_iStaffAnimPlayNormal, s_sStaffAnimPlayNormal, building);
    AUnitFactoryUnitType::GetUnitAttribute(m_iStaffAnimPlayCower, s_sStaffAnimPlayCower, building);
    const PProperties* traits = AUnitFactoryUnitType::GetSubSection(s_sTraits, properties);
    if (traits)
    {
        AUnitFactoryUnitType::GetUnitAttribute(m_iMaxHealth, s_sHealth, traits);
    }
}
