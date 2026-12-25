// AUnitComponent: base of the components that make up a unit.
#include "AUnitComponent.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitComponent)

void AUnitComponent::DebugCreateAllSlaveUnits()
{
}

void AUnitComponent::RunPostCreatedGameState()
{
}

bool AUnitComponent::HasPostCreatedGameState()
{
    return false;
}

void AUnitComponent::VisitorAtBuildingEffect(AVisitorInterface* visitor)
{
}

void AUnitComponent::AffectTemptation(AVisitorTemptation& temptation)
{
}

int AUnitComponent::GetCapacity() const
{
    return 0;
}

int AUnitComponent::GetPopulation() const
{
    return 0;
}

const AUnit* AUnitComponent::GetOwner() const
{
    return m_pOwner->m_pUnit;
}

void AUnitComponent::SetDoUpdate(bool doUpdate)
{
    m_bDoUpdate = doUpdate;
}

void AUnitComponent::PostDeserialiseLink()
{
}

bool AUnitComponent::Deserialise(ASaveData& data)
{
    return true;
}

bool AUnitComponent::Serialise(ASaveData& data)
{
    return true;
}

void AUnitComponent::OnPostCreate()
{
}

void AUnitComponent::UnitPathAnimationEnd(AUnit& unit, int path)
{
}

void AUnitComponent::UnitPathAnimationStart(AUnit& unit, int path)
{
}

void AUnitComponent::UnitDequeuedPath(AUnit& unit, int path)
{
}

void AUnitComponent::UnitEnqueuedPath(AUnit& unit, int path)
{
}

void AUnitComponent::UnitExitedPath(AUnit& unit, int path)
{
}

void AUnitComponent::UnitEnteredPath(AUnit& unit, int path)
{
}

float AUnitComponent::GetPathExitDelay(const AUnit& unit, int path)
{
    return 0.0f;
}

bool AUnitComponent::IsPathExitUnlocked(const AUnit& unit, int path)
{
    return true;
}

bool AUnitComponent::IsPathEntryUnlocked(const AUnit& unit, int path)
{
    return true;
}

bool AUnitComponent::IsPathAllowed(const AUnit& unit, int path)
{
    return true;
}

int AUnitComponent::GetPathCodeForName(const Toshi::TPCString& name)
{
    return 0;
}

AUnitComponent::AUserAestheticState AUnitComponent::GetUserAestheticState(AUnit& unit, int path)
{
    return static_cast<AUserAestheticState>(0);
}

AAccessorTable* AUnitComponent::GetAccessorTable()
{
    return 0;
}

const Toshi::TClass* AUnitComponent::GetStaticDataClass()
{
    return 0;
}

void AUnitComponent::Imp_UpdateControl(float deltaTime)
{
}

const AUnitStaticData* AUnitComponent::GetUnitStaticData() const
{
    AUnitFactoryUnitType* type = m_pOwner->m_pUnit->m_pTypeInfo;
    return type->m_aUnitStaticData.m_data[m_iStaticDataIndex];
}

AUnitStaticData* AUnitComponent::GetUnitStaticData()
{
    AUnitFactoryUnitType* type = m_pOwner->m_pUnit->m_pTypeInfo;
    return type->m_aUnitStaticData.m_data[m_iStaticDataIndex];
}

float AUnitComponent::GetPopulationRatio() const
{
    int capacity = GetCapacity();
    int population = GetPopulation();
    if (capacity == 0)
    {
        return 0.0f;
    }
    return (float)population / capacity;
}

void AUnitComponent::InitialiseAllToshiStatics()
{
    m_sClass.RecurseTree(0, 0, f4f3f80, 0);
}

void AUnitComponent::SetOwner(AUnit& unit)
{
    m_pOwner = unit.m_oProxy;
}
