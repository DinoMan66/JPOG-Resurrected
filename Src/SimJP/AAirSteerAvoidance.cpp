// AAirSteer: the units that an aircraft keeps clear of.
#include "AAirSteer.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AUnitStaff.h"
#include "TMath.h"
#include "TSystem.h"

// The unit with the lower number has to give way
int AAirSteer::GetCollisionPriority(AUnit* unit)
{
    int priority = Toshi::TMath::MAXINT;
    static Toshi::TPCString s_sRangerHelicopter = Toshi::TSystem::GetCStringPool()->Get("rgrcopt");
    static Toshi::TPCString s_sVisitorHelicopter = Toshi::TSystem::GetCStringPool()->Get("viscopt");
    if (unit->GetSteer().IsA(AAirSteer::m_sClass) && !static_cast<AAirSteer&>(unit->GetSteer()).m_bHardCollisions)
    {
        priority = 0;
    }
    else if (unit->IsExactly(*m_pParentClass))
    {
        priority = 1;
    }
    else if (!unit->IsHelicopter())
    {
        priority = 5;
    }
    else if (static_cast<AUnitStaff*>(unit)->UserHasControl())
    {
        priority = 2;
    }
    else if (unit->GetTypeInfo()->GetTypeName() == s_sRangerHelicopter)
    {
        priority = 4;
    }
    else if (unit->GetTypeInfo()->GetTypeName() == s_sVisitorHelicopter)
    {
        priority = 3;
    }
    return priority;
}

void AAirSteer::UpdateProxUnits(float deltaTime, bool force)
{
    if (force || !m_bUnk251)
    {
        m_bUnk251 = true;
        unsigned int count = 0;
        AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(GetPosition(), m_fHashRadius, count, true, 500, false, 0);
        AUnit* owner = &GetParentUnit();
        m_iNumAvoidedUnits = 0;
        for (unsigned int i = 0; i < count; i++)
        {
            AProxUnit& proxUnit = units[i];
            AUnit* unit = proxUnit.m_pUnit;
            if (m_iNumAvoidedUnits >= 20)
            {
                break;
            }
            if (owner != unit && unit->IsHashing() && (unit->GetSteer().IsA(AAirSteer::m_sClass) || unit->IsExactly(*m_pParentClass)))
            {
                m_aAvoidedUnits[m_iNumAvoidedUnits++].f62d8e0(proxUnit);
            }
        }
    }
}
