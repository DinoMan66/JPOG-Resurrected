// ADriveSystemTypes (SimJP.exe): constructors and destructors of the ADriveSystem subclasses.
#include "ADriveClasses.h"
#include "TNewDelete.h"

ADinosaurDriveSystem::ADinosaurDriveSystem()
{
}

ADinosaurDriveSystem::~ADinosaurDriveSystem()
{
}

AHumanDriveSystem::AHumanDriveSystem()
{
}

AHumanDriveSystem::~AHumanDriveSystem()
{
}

bool ADinosaurDriveSystem::Create(const AActiveUnit& unit)
{
    m_iNumDriveGroups = 5;
    m_apDriveGroups = new ADriveGroup*[m_iNumDriveGroups];
    m_apDriveGroups[0] = new ACommandDriveGroup;
    m_apDriveGroups[1] = new ASelfPreservationDriveGroup;
    m_apDriveGroups[2] = new ADirectiveDriveGroup;
    m_apDriveGroups[3] = new ABiologicalDriveGroup;
    m_apDriveGroups[4] = new APsychologicalDriveGroup;
    for (int i = 0; i < m_iNumDriveGroups; i++)
    {
        m_apDriveGroups[i]->Create(unit);
    }
    return true;
}

bool AHumanDriveSystem::Create(const AActiveUnit& unit)
{
    m_iNumDriveGroups = 4;
    m_apDriveGroups = new ADriveGroup*[m_iNumDriveGroups];
    m_apDriveGroups[0] = new ASelfPreservationDriveGroup;
    m_apDriveGroups[1] = new ADirectiveDriveGroup;
    m_apDriveGroups[2] = new AHumanBioDriveGroup;
    m_apDriveGroups[3] = new AHumanPsychDriveGroup;
    for (int i = 0; i < m_iNumDriveGroups; i++)
    {
        m_apDriveGroups[i]->Create(unit);
    }
    return true;
}
