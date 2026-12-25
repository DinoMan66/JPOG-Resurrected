// AUnitManager: writing the units and the references to them.
#include "AUnitManager.h"
#include "ADiseaseManager.h"
#include "AFlockManager.h"
#include "ASaveData.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitIcons.h"
#include "TNewDelete.h"
#include "TSystem.h"

void AUnitManager::SerialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    AUnit* unit = proxy == 0 ? 0 : proxy->GetUnit();
    unsigned int uid = unit == 0 ? 0 : unit->GetUID();
    data.PutValue("UnitPtr", uid);
}

void AUnitManager::DeserialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    unsigned int uid;
    data.GetValue("UnitPtr", uid);
    if (uid == 0)
    {
        proxy = 0;
    }
    else
    {
        m_oUIDMap.Retrieve(uid, proxy);
    }
}

// Whether a unit of this type was made before
bool AUnitManager::BeenCreated(const Toshi::TPCString& typeName) const
{
    return m_oBeenCreated.Contains(typeName);
}

void AUnitManager::SerialiseTest()
{
    Toshi::TWString text;
    for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (it->IsSerialiseable() == true)
        {
            it->SerialiseTest();
        }
    }
}

bool AUnitManager::Serialise(ASaveData& data)
{
    data.StartSubSection("BeenCreatedList");
    int numTypes = m_oBeenCreated.Count();
    data.PutValue("Count", numTypes);
    for (THashMap<bool>::Iterator type = m_oBeenCreated.Begin(); type != m_oBeenCreated.End(); ++type)
    {
        data.PutValue("UnitType", type->m_oKey);
    }
    data.EndSubSection("BeenCreatedList");
    data.f4a29f0(m_pUnitIcons);

    Toshi::TWString text;
    int numUnits = 0;
    Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin();
    for (; it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (it->IsSerialiseable() == true)
        {
            numUnits++;
        }
    }
    data.StartSubSection("Units");
    data.PutValue("NumUnits", numUnits);
    for (it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (it->IsSerialiseable() == true)
        {
            data.StartSubSection("Unit");
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            Toshi::TPCString name = pool->Get(it->GetTypeInfo()->m_oTypeName.GetCString().GetString(0));
            data.PutValue("Name", name);
            unsigned int uid = it->GetUID();
            data.PutValue("UnitUID", uid);
            it->Serialise(data);
            data.EndSubSection("Unit");
        }
    }
    data.EndSubSection("Units");
    m_pFlockManager->Serialise(data);
    m_pDiseaseManager->Serialise(data);
    return true;
}
