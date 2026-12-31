// ADinoBehaviourLOD: what the drives do to a dinosaur that runs no behaviour file.
#include "ADinoBehaviourLOD.h"
#include "AActiveUnit.h"

void ADinoBehaviourLOD::UpdateBehaviour(AActiveUnit* unit, ADrivesEnumeration::DRIVES_ENUMERATION drive, float deltaTime)
{
    m_fDeltaTime = deltaTime;
    UpdateGeneral(unit);
    switch (drive)
    {
    case ADrivesEnumeration::DRIVE_IDLE:
        return;
    case ADrivesEnumeration::DRIVE_EAT:
        UpdateHunger(unit);
        return;
    case ADrivesEnumeration::DRIVE_DRINK:
        UpdateThirst(unit);
        return;
    case ADrivesEnumeration::DRIVE_DEFECATE:
        UpdateDefecate(unit);
        return;
    case ADrivesEnumeration::DRIVE_SLEEP:
        UpdateSleep(unit);
        return;
    case ADrivesEnumeration::DRIVE_REST:
        UpdateExhaustion(unit);
        return;
    case ADrivesEnumeration::DRIVE_TERRITORY:
        UpdateTerritory(unit);
        return;
    case ADrivesEnumeration::DRIVE_FLEE:
        UpdateFlee(unit);
        return;
    case ADrivesEnumeration::DRIVE_DEFEND:
        UpdateDefend(unit);
        return;
    case ADrivesEnumeration::DRIVE_SOCIAL:
        UpdatePlay(unit);
        return;
    case ADrivesEnumeration::DRIVE_COMMUNICATE:
        UpdateCommunicate(unit);
        return;
    case ADrivesEnumeration::DRIVE_MATE:
        UpdateMate(unit);
        return;
    case ADrivesEnumeration::DRIVE_DIRECTIVE:
        UpdateDirective(unit);
        return;
    case ADrivesEnumeration::DRIVE_COMMAND:
        UpdateDirective(unit);
        return;
    }
}
