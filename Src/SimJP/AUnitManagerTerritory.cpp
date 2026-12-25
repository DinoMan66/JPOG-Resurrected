// AUnitManager: the markings of the territories that are fading in or out.
#include "AUnitManager.h"
#include "ATerritoryDecalUpdate.h"
#include "TNewDelete.h"

void AUnitManager::SetTerritoryDecalUpdate(AUnitTerritory& territory, float duration)
{
    ATerritoryDecalUpdate* update = 0;
    for (Toshi::TNodeList<ATerritoryDecalUpdate>::Iterator it = m_oTerritoryDecalUpdates.Begin(); it != m_oTerritoryDecalUpdates.End(); ++it)
    {
        if (it->IsTerritory(territory) == true)
        {
            update = it.Get();
            break;
        }
    }
    if (update == 0)
    {
        update = new ATerritoryDecalUpdate;
    }
    update->SetUpdateOn(territory, duration);
    m_oTerritoryDecalUpdates.InsertTail(update);
}

void AUnitManager::UpdateTerritoryDecals(float deltaTime)
{
    Toshi::TNodeList<ATerritoryDecalUpdate>::Iterator it = m_oTerritoryDecalUpdates.Begin();
    while (it != m_oTerritoryDecalUpdates.End())
    {
        ATerritoryDecalUpdate* update = it.Get();
        ++it;
        if (update->Update(deltaTime) == true)
        {
            delete m_oTerritoryDecalUpdates.Remove(update);
        }
    }
}

void AUnitManager::DeserialiseUnitProxyArray(ASaveData& data, Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >& proxies)
{
    int count;
    data.GetValue("ArrayCount", count);
    proxies.SetCount(count);
    for (int i = 0; i < count; i++)
    {
        DeserialiseUnitProxy(data, proxies[i]);
    }
}
