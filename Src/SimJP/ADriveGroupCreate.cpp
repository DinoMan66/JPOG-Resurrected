// The drive groups: the drives each of them holds.
#include "ACommandDrive.h"
#include "ADirectiveDrive.h"
#include "ADriveClasses.h"
#include "AExhaustionDrive.h"
#include "ALeaveParkDrive.h"
#include "ADrive.h"
#include "ADeadDrive.h"
#include "ADefendDrive.h"
#include "AFleeDrive.h"
#include "AFlockDrive.h"
#include "AHurtDrive.h"
#include "ALureDrive.h"
#include "APlayDrive.h"
#include "ASleepDrive.h"
#include "AStressDrive.h"
#include "TNewDelete.h"

bool ACommandDriveGroup::Create(const AActiveUnit& unit)
{
    m_iNumDrives = 1;
    m_apDrives = new ADrive*[m_iNumDrives];
    m_apDrives[0] = new ACommandDrive;
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Create(i, unit);
    }
    return true;
}

bool ADirectiveDriveGroup::Create(const AActiveUnit& unit)
{
    m_iNumDrives = 1;
    m_apDrives = new ADrive*[m_iNumDrives];
    m_apDrives[0] = new ADirectiveDrive;
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Create(i, unit);
    }
    return true;
}

bool AHumanBioDriveGroup::Create(const AActiveUnit& unit)
{
    m_iNumDrives = 5;
    m_apDrives = new ADrive*[m_iNumDrives];
    m_apDrives[0] = new AExhaustionDrive;
    m_apDrives[1] = new AHungerDrive;
    m_apDrives[2] = new AThirstDrive;
    m_apDrives[3] = new ADefecateDrive;
    m_apDrives[4] = new ALeaveParkDrive;
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Create(i, unit);
    }
    return true;
}

bool ABiologicalDriveGroup::Create(const AActiveUnit& unit)
{
    m_iNumDrives = 9;
    m_apDrives = new ADrive*[m_iNumDrives];
    m_apDrives[0] = new ATerritoryDrive;
    m_apDrives[1] = new AFlockDrive;
    m_apDrives[2] = new ASleepDrive;
    m_apDrives[3] = new ASickDrive;
    m_apDrives[4] = new AHungerDrive;
    m_apDrives[5] = new AThirstDrive;
    m_apDrives[6] = new ADefecateDrive;
    m_apDrives[7] = new AStressDrive;
    m_apDrives[8] = new ALureDrive;
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Create(i, unit);
    }
    InitHysteresis(*m_apDrives[2], 0.1f, 1.01f);
    InitHysteresis(*m_apDrives[6], 0.05f, 0.9f);
    InitHysteresis(*m_apDrives[3], 0.1f, 0.8f);
    InitHysteresis(*m_apDrives[4], 0.25f, 0.75f);
    InitHysteresis(*m_apDrives[5], 0.17f, 0.8f);
    return true;
}

bool APsychologicalDriveGroup::Create(const AActiveUnit& unit)
{
    m_iNumDrives = 2;
    m_apDrives = new ADrive*[m_iNumDrives];
    m_apDrives[1] = new ADefTerritoryDrive;
    m_apDrives[0] = new APlayDrive;
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Create(i, unit);
    }
    return true;
}

bool ASelfPreservationDriveGroup::Create(const AActiveUnit& unit)
{
    m_iNumDrives = 7;
    m_apDrives = new ADrive*[m_iNumDrives];
    m_apDrives[0] = new ADeadDrive;
    m_apDrives[1] = new ASedateDrive;
    m_apDrives[2] = new AExhaustionDrive;
    m_apDrives[6] = new AMusterDrive;
    m_apDrives[3] = new AFleeDrive;
    m_apDrives[4] = new ADefendDrive;
    m_apDrives[5] = new AHurtDrive;
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Create(i, unit);
    }
    InitHysteresis(*m_apDrives[2], 0.3f, 0.98f);
    return true;
}

bool AHumanPsychDriveGroup::Create(const AActiveUnit& unit)
{
    m_iNumDrives = 3;
    m_apDrives = new ADrive*[m_iNumDrives];
    m_apDrives[0] = new AExhaustionDrive;
    m_apDrives[1] = new AHungerDrive;
    m_apDrives[2] = new AThirstDrive;
    for (int i = 0; i < m_iNumDrives; i++)
    {
        m_apDrives[i]->Create(i, unit);
    }
    return true;
}
