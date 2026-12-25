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
        break;
    case ADrivesEnumeration::DRIVE_EAT:
        UpdateHunger(unit);
        break;
    case ADrivesEnumeration::DRIVE_DRINK:
        UpdateThirst(unit);
        break;
    case ADrivesEnumeration::DRIVE_DEFECATE:
        UpdateDefecate(unit);
        break;
    case ADrivesEnumeration::DRIVE_SLEEP:
        UpdateSleep(unit);
        break;
    case ADrivesEnumeration::DRIVE_REST:
        UpdateExhaustion(unit);
        break;
    case ADrivesEnumeration::DRIVE_TERRITORY:
        UpdateTerritory(unit);
        break;
    case ADrivesEnumeration::DRIVE_FLEE:
        UpdateFlee(unit);
        break;
    case ADrivesEnumeration::DRIVE_DEFEND:
        UpdateDefend(unit);
        break;
    case ADrivesEnumeration::DRIVE_SOCIAL:
        UpdatePlay(unit);
        break;
    case ADrivesEnumeration::DRIVE_COMMUNICATE:
        UpdateCommunicate(unit);
        break;
    case ADrivesEnumeration::DRIVE_MATE:
        UpdateMate(unit);
        break;
    case ADrivesEnumeration::DRIVE_DIRECTIVE:
        UpdateDirective(unit);
        break;
    case ADrivesEnumeration::DRIVE_COMMAND:
        UpdateDirective(unit);
        break;
    }
}
