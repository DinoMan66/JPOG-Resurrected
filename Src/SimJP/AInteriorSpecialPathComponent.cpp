// AInteriorSpecialPath: a path that a component of the building controls.
#include "AInteriorAnimatingPath.h"
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "AUnitBuilding.h"
#include "AUnitComponent.h"
#include "TNewDelete.h"

AInteriorSpecialPath::AInteriorSpecialPath()
    : m_fExitTime(-1.0f)
{
}

AInteriorSpecialPath::~AInteriorSpecialPath()
{
}

void AInteriorSpecialPath::Create(AUnitBuilding& building, AInteriorPathData* data)
{
    AInteriorPath::Create(building, data);
    m_oBuilding = building.m_oProxy;
}

bool AInteriorSpecialPath::IsPathAllowed(AUnit& unit, AInteriorPath::AUserData& user)
{
    AInteriorSpecialPathData* data = static_cast<AInteriorSpecialPathData*>(m_pData);
    AUnitComponent* component = GetComponent();
    if (component)
    {
        return component->IsPathAllowed(unit, data->m_iPathCode);
    }
    return AInteriorPath::IsPathAllowed(unit, user);
}

bool AInteriorSpecialPath::IsPathEntryUnlocked(AUnit& unit, AInteriorPath::AUserData& user)
{
    AInteriorSpecialPathData* data = static_cast<AInteriorSpecialPathData*>(m_pData);
    AUnitComponent* component = GetComponent();
    if (component)
    {
        return component->IsPathEntryUnlocked(unit, data->m_iPathCode);
    }
    return AInteriorPath::IsPathEntryUnlocked(unit, user);
}

void AInteriorSpecialPath::UnitExitedPath(AUnit& unit, AInteriorPath::AUserData& user)
{
    AInteriorPath::UnitExitedPath(unit, user);
    AInteriorSpecialPathData* data = static_cast<AInteriorSpecialPathData*>(m_pData);
    m_fExitTime = -1.0f;
    AUnitComponent* component = GetComponent();
    if (component)
    {
        component->UnitExitedPath(unit, data->m_iPathCode);
    }
    if (data->m_oUnitTransform.m_pTransform)
    {
        static_cast<AActiveUnit&>(unit).GetAnimatableObject()->m_pModelInstance->m_oAttachedTransform.RemoveTransform();
    }
}

void AInteriorSpecialPath::UnitEnqueue(AUnit& unit, AInteriorPath::AUserData& user)
{
    AInteriorSpecialPathData* data = static_cast<AInteriorSpecialPathData*>(m_pData);
    AUnitComponent* component = GetComponent();
    if (component)
    {
        component->UnitEnqueuedPath(unit, data->m_iPathCode);
    }
}

void AInteriorSpecialPath::UnitDequeue(AUnit& unit, AInteriorPath::AUserData& user)
{
    AInteriorSpecialPathData* data = static_cast<AInteriorSpecialPathData*>(m_pData);
    AUnitComponent* component = GetComponent();
    if (component)
    {
        component->UnitDequeuedPath(unit, data->m_iPathCode);
    }
}
