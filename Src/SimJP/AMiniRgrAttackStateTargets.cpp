// AMiniRgrAttackState: what each mode can be aimed at.
#include "AMiniRgrAttackState.h"
#include "ACommonBuildingComponent.h"
#include "AUnitBuilding.h"
#include "AUnitDinosaur.h"
#include "AVisitorInterface.h"

// Mode 11 accepts the targets of every mode
bool AMiniRgrAttackState::IsPossibleTarget(AUnit* unit, Mode mode) const
{
    if (unit == 0 || unit->IsDying())
    {
        return false;
    }
    bool possible = false;
    bool all = mode == 11;
    if (mode == 3 || all)
    {
        possible |= ((m_uiSedateFlags & 1) && unit->IsDinosaur() && !unit->IsUnitDead() && static_cast<AUnitDinosaur*>(unit)->IsCarnivore())
                    | ((m_uiSedateFlags & 2) && unit->IsDinosaur() && !unit->IsUnitDead() && !static_cast<AUnitDinosaur*>(unit)->IsCarnivore());
    }
    if (mode == 4 || all)
    {
        possible |= ((m_uiRetireFlags & 1) && unit->IsDinosaur() && !unit->IsUnitDead() && unit->GetCurrentlyInsideBuilding() == 0 && static_cast<AUnitDinosaur*>(unit)->IsCarnivore())
                    | ((m_uiRetireFlags & 2) && unit->IsDinosaur() && !unit->IsUnitDead() && unit->GetCurrentlyInsideBuilding() == 0 && !static_cast<AUnitDinosaur*>(unit)->IsCarnivore())
                    | ((m_uiRetireFlags & 4) && unit->IsExactly(*m_unk9F4) && static_cast<AUnitBuilding*>(unit)->GetCommonBuildingComponent()->GetHealth() > 0)
                    | ((m_uiRetireFlags & 8) && unit->IsExactly(*m_unk9F8) && static_cast<AUnitBuilding*>(unit)->GetCommonBuildingComponent()->GetHealth() > 0);
    }
    if (mode == 6 || all)
    {
        possible |= (!unit->IsUnitDead() && unit->IsDinosaur());
    }
    if ((mode == 7 || all) && unit->IsVisitor())
    {
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(unit);
        possible |= (m_bScenario && visitor->CanBeRescued()) || (visitor->IsOffRoad() && visitor->CanBeRescued());
    }
    if (mode == 5 || all)
    {
        possible |= (!unit->IsUnitDead() && unit->IsDinosaur() && unit->IsSick());
    }
    if (mode == 8 || all)
    {
        possible |= (!unit->IsUnitDead() && unit->IsDinosaur());
    }
    return possible;
}
