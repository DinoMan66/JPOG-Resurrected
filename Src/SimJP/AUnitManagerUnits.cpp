// AUnitManager: creating, finding and destroying units.
#include "AUnitManager.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "ASteer.h"
#include "ARoadSegment.h"
#include "ATerritoryDecalUpdate.h"
#include "ASaveData.h"
#include "AParticleSystem.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TSystem.h"
#include "TNodeWrapper.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void AUnitManager::SetAllUnitTimeStamps(unsigned int timeStamp)
{
    for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (!(it->m_uiUnitFlags & AUnit::UNITFLAG_DYING))
        {
            it->SetHashTimeStamp(timeStamp);
        }
    }
}

void AUnitManager::SetAllUnitLOD(AUnit::AUnitLOD lod)
{
    for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (!(it->m_uiUnitFlags & AUnit::UNITFLAG_DYING))
        {
            it->SetSimLOD(lod);
        }
    }
}

AUnit* AUnitManager::CreateStandAloneUnit(const char* name)
{
    Toshi::TPCString typeName = Toshi::TSystem::GetCStringPool()->Get(name);
    AUnitFactoryUnitType* type = m_oUnitFactory.GetUnitType(typeName);
    AUnit* unit = type == 0 ? 0 : m_oUnitFactory.CreateUnit(*type);
    if (unit)
    {
        AUnit::m_pUnitManager = this;
        unit->m_uiUID = m_uiNextUID++;
        m_oUIDMap.Store(*unit, unit->m_oProxy);
        if (!unit->OnCreate())
        {
            delete unit;
            return 0;
        }
    }
    return unit;
}

void AUnitManager::DestroyUnit(AUnit* unit)
{
    if (unit && !(unit->m_uiUnitFlags & AUnit::UNITFLAG_DYING))
    {
        g_oTheApp.GetRootTask()->GetParticleSystem()->StopOwnedParticles(unit);
        RemoveTypeLookup(*unit);
        AttemptFastLookupRemove(*unit);
        m_oUnitHash.UnitRelease(*unit);
        unit->OnDestroy();
        unit->m_oProxy->m_pUnit = 0;
        m_oUnitFactory.DestroyUnit(unit);
    }
}

void AUnitManager::DestroyStandAloneUnit(AUnit* unit)
{
    if (unit && !(unit->m_uiUnitFlags & AUnit::UNITFLAG_DYING))
    {
        unit->OnDestroy();
        unit->m_oProxy->m_pUnit = 0;
        m_oUnitFactory.DestroyUnit(unit);
    }
}

void AUnitManager::RemoveTerritoryDecalUpdate(AUnitTerritory& territory)
{
    for (Toshi::TNodeList<ATerritoryDecalUpdate>::Iterator it = m_oTerritoryDecalUpdates.Begin(); it != m_oTerritoryDecalUpdates.End(); ++it)
    {
        if (it->IsTerritory(territory) == true)
        {
            delete m_oTerritoryDecalUpdates.Remove(it.Get());
            return;
        }
    }
}

unsigned int AUnitManager::GetNumUnits(const char* name)
{
    AUnitFactoryUnitType* type = m_oUnitFactory.GetUnitType(Toshi::TSystem::GetCStringPool()->Get(name));
    if (type)
    {
        return type->m_uiNumUnits;
    }
    return 0;
}

void AUnitManager::FindUnitsInBuilding(const AUnit& building, Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& units)
{
    for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (!(it->m_uiUnitFlags & AUnit::UNITFLAG_DYING) && it->m_pSteer->IsInBuilding(building))
        {
            units.InsertTail(new Toshi::TNodeWrapper<AUnit>(it.Get()));
        }
    }
}

void AUnitManager::FindUnitsOnRoadSegment(const ARoadSegment& segment, Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& units)
{
    int userCount = segment.GetUserCount();
    int count = 0;
    for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (!(it->m_uiUnitFlags & AUnit::UNITFLAG_DYING) && it->m_pSteer->IsOnRoadSegment(segment))
        {
            units.InsertTail(new Toshi::TNodeWrapper<AUnit>(it.Get()));
            count++;
            if (count == userCount)
            {
                return;
            }
        }
    }
}

AUnit* AUnitManager::FindUnitOfType(const AUnitFactoryUnitType* type, Toshi::TNodeList<AUnit>::Iterator& it)
{
    for (; it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (!(it->m_uiUnitFlags & AUnit::UNITFLAG_DYING) && type == it->m_pTypeInfo)
        {
            AUnit* unit = it.Get();
            ++it;
            return unit;
        }
    }
    it = m_oUnitList.End();
    return 0;
}

void AUnitManager::ForceRemoveDyingUnits()
{
    Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin();
    while (it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()))
    {
        if (it->m_uiUnitFlags & AUnit::UNITFLAG_DYING)
        {
            AUnit* unit = it.Get();
            ++it;
            delete m_oUnitList.Remove(unit);
        }
        else
        {
            ++it;
        }
    }
}

void AUnitManager::SerialiseUnitProxyList(ASaveData& data, Toshi::TNodeList<AUnitProxyNode>& units)
{
    data.StartSubSection("ProxyList");
    data.PutValue("ListLength", units.Count());
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
    {
        SerialiseUnitProxy(data, it->m_oProxy);
    }
    data.EndSubSection("ProxyList");
}

void AUnitManager::DeserialiseUnitProxyList(ASaveData& data, Toshi::TNodeList<AUnitProxyNode>& units)
{
    units.DeleteAll();
    int count = 0;
    Toshi::TManagedPtr<AUnitProxy> proxy;
    data.StartSubSection("ProxyList");
    data.GetValue("ListLength", count);
    for (int i = 0; i < count; i++)
    {
        DeserialiseUnitProxy(data, proxy);
        units.InsertTail(new AUnitProxyNode(proxy));
    }
    data.EndSubSection("ProxyList");
}

void AUnitManager::DestroyAllUnits()
{
    m_unk19260 = 0;
    for (Toshi::TNodeList<AUnit>::Iterator it = m_oUnitList.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(m_oUnitList.End()); ++it)
    {
        if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING))
        {
            DestroyUnit(it.Get());
        }
    }
    m_oUnitList.DeleteAll();
}

void AUnitManager::OnActivate()
{
    Toshi::TTask::OnActivate();
}
