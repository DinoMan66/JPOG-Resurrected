// AUnitFood: food placed in the park.
#include "ACreatureSteer.h"
#include "AUnitManager.h"
#include "AUnitFood.h"
#include "TNewDelete.h"
#include "AUnitTraits.h"
#include "ADynamicsSteer.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"

Toshi::TClass& AUnitFood::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AUnitFood::CreateObject()
{
    return new AUnitFood;
}

Toshi::TObject* __stdcall AUnitFood::CreateObjectInPlace(void* p)
{
    return new (p) AUnitFood;
}

void __stdcall AUnitFood::InitialiseStatic()
{
    StaticGetOrders();
}

void __stdcall AUnitFood::DeinitialiseStatic()
{
}

AUnitFood::AUnitFood()
{
}

int AUnitFood::GetNumTraits() const
{
    return 0x33;
}

Toshi::TClass& AUnitFood::GetSteerClass() const
{
    return ACreatureSteer::m_sClass;
}

bool AUnitFood::OnCreate()
{
    return AActiveUnit::OnCreate();
}

int AUnitFood::GetTraitIndex(const Toshi::TCString& name)
{
    for (int i = 0; i < 18; i++)
    {
        if (name.CompareNoCase(AUnitTraits::GetTraitStringDirect(static_cast<ETRAIT_TYPES>(3), i), -1) == 0)
        {
            return i;
        }
    }
    return AActiveUnit::GetTraitIndex(name);
}

void AUnitFood::RefreshObject()
{
    if (!(m_uiUnitFlags & 0x200) && m_pSteer->IsA(ADynamicsSteer::m_sClass) == true)
    {
        ADynamicsSteer* steer = static_cast<ADynamicsSteer*>(m_pSteer);
        if (steer->IsAtRest() == true)
        {
            steer->SetVelocity(Toshi::TVector3(0.0f, 0.0f, 0.0f));
            Toshi::TVector3 position = steer->GetPosition();
            AParkManager::GetTerrain()->SafeGetHeight(position);
            steer->SetPosition(position);
        }
    }
}

void AUnitFood::DestroyOldestUnits(const Toshi::TClass& unitClass, int count, bool immediately)
{
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    Toshi::TNodeList<AUnit>& units = unitManager->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
    {
        if (unitClass.IsExactly(it->GetClass()) && (it->IsDying() || !it->GetCurrentlyInsideBuilding()))
        {
            count--;
            if (!immediately)
            {
                if (!it->IsDying() && !it->IsUnitDead())
                {
                    it->HurtUnit(AUnit::DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(7), 0);
                }
            }
            else if (!it->IsDying())
            {
                unitManager->DestroyUnit(it.Get());
            }
            if (count == 0)
            {
                break;
            }
        }
    }
}
