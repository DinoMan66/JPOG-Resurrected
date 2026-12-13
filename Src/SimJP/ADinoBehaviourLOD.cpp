// ADinoBehaviourLOD: one level of detail of dinosaur behaviour.
#include "AActiveUnit.h"
#include "ADinoBehaviourLOD.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinoBehaviourLOD)

void ADinoBehaviourLOD::UpdateDirective(AActiveUnit* unit)
{
}

void ADinoBehaviourLOD::UpdateMate(AActiveUnit* unit)
{
}

void ADinoBehaviourLOD::UpdatePlay(AActiveUnit* unit)
{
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
