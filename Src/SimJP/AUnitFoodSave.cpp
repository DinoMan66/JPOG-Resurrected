// AUnitFood: saving.
#include "AUnitFood.h"
#include "TSystem.h"
#include "TNewDelete.h"
#include "AUnitTerritory.h"
#include "ADinoPerception.h"
#include "ASaveData.h"
#include "AUnitManager.h"

bool AUnitFood::Serialise(ASaveData& data)
{
    bool saved = AActiveUnit::Serialise(data);
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_pDispenserOwner);
    return saved;
}

// Old saves hold bales that still had the parts of a dinosaur.
bool AUnitFood::Deserialise(ASaveData& data)
{
    int version = data.GetClassVersionMajor(m_sClass);
    bool oldBale = version <= 2 && Toshi::TSystem::StringCompare(GetClass().GetName(), "AUnitFoodBale", -1) == 0;
    if (oldBale)
    {
        m_pDriveManager = new ADriveManager;
        m_pDriveManager->Create(*this);
        m_pPerception = new ADinoPerception;
        m_pTerritory = new AUnitTerritory;
    }
    bool loaded = AActiveUnit::Deserialise(data);
    if (version > 1)
    {
        AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_pDispenserOwner);
    }
    if (oldBale)
    {
        delete m_pDriveManager;
        delete m_pPerception;
        delete m_pTerritory;
        m_pDriveManager = 0;
        m_pPerception = 0;
        m_pTerritory = 0;
    }
    return loaded;
}
