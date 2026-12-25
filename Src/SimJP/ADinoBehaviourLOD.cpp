// ADinoBehaviourLOD: one level of detail of dinosaur behaviour.
#include "AActiveUnit.h"
#include "ADinoBehaviourLOD.h"
#include "TNewDelete.h"

void ADinoBehaviourLOD::UpdateMate(AActiveUnit* unit)
{
}

void ADinoBehaviourLOD::UpdatePlay(AActiveUnit* unit)
{
}

// The targeted unit is looked up and not used yet
void ADinoBehaviourLOD::UpdateCommunicate(AActiveUnit* unit)
{
    unit->GetTargetedUnit();
}

void ADinoBehaviourLOD::UpdateDefend(AActiveUnit* unit)
{
    SimFight(unit);
}

void ADinoBehaviourLOD::UpdateTerritory(AActiveUnit* unit)
{
    if (m_iState != 10)
    {
        unit->SeekRandomPointInsideTerritory(0.3f);
        m_iState = 10;
    }
}

ADinoBehaviourLOD::ADinoBehaviourLOD()
{
}

ADinoBehaviourLOD::~ADinoBehaviourLOD()
{
}
