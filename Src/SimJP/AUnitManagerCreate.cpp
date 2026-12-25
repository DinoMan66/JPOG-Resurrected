// AUnitManager: making units for others; calls the functions of AUnitManagerCreateUnits.cpp out of line.
#include "ATerritoryDecalUpdate.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AUnit.h"
#include "TSystem.h"

AUnitManager::AUnitManager()
    : m_uiFlags(0), m_pNNetManager(0), m_pBehaviourManager(0), m_pFlockManager(0), m_pDiseaseManager(0), m_pUnitIcons(0), m_unk19260(0),
      m_oUnitActionEmitter(this), m_oUnitCreationEmitter(this)
{
    ms_pSingleton = this;
    m_uiNextUID = 1;
    m_bUnitControlUpdate = true;
    m_bUnitAestheticUpdate = true;
    m_bUnitMovementUpdate = true;
}

AUnit* AUnitManager::CreateUnit(const Toshi::TPCString& typeName, const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    AUnit* unit = CreateNonInitUnit(typeName);
    unit->InitialiseUnit(position, direction);
    unit->OnPostCreate();
    AUnitCreationEvent event(unit);
    m_oUnitCreationEmitter.Throw(event);
    InsertTypeLookup(*unit);
    return unit;
}
