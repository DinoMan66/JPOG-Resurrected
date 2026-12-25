// AUnitManager: making units and taking them out of the lists by drive and by type.
#include "AUnitManager.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"
#include "TSystem.h"

void AUnitManager::ForceHashUnit(AUnit& unit)
{
    m_oUnitHash.UnitHash(unit, unit.IsHashException());
}

void AUnitManager::FastLookupRemove(AUnit& unit, unsigned char type)
{
    Toshi::TNodeList<AUnitProxyNode>& units = m_aFastLookupLists[type];
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
    {
        if (&unit == it->GetProxy()->m_pUnit)
        {
            delete units.Remove(it.Get());
            return;
        }
    }
}

void AUnitManager::RemoveTypeLookup(AUnit& unit)
{
    for (int i = 0; i < 2; i++)
    {
        Toshi::TNodeList<AUnitProxyNode>& units = m_aTypeLookupLists[i];
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
        {
            if (&unit == it->GetProxy()->m_pUnit)
            {
                delete units.Remove(it.Get());
                return;
            }
        }
    }
}

// The units called "vpsm..." and "vpsf..." are read from the types "vism..." and "visf...".
AUnit* AUnitManager::CreateNonInitUnit(const Toshi::TPCString& typeName)
{
    Toshi::TPCString name = typeName;
    if (name->Length() > 4)
    {
        const Toshi::TCString& text = *name.operator->();
        if (text[0] == 'v' && text[1] == 'p' && text[2] == 's' && (text[3] == 'm' || text[3] == 'f'))
        {
            Toshi::TCString visitorName(text);
            visitorName[1] = 'i';
            name = Toshi::TSystem::GetCStringPool()->Get(visitorName);
        }
    }
    AUnitFactoryUnitType* type = m_oUnitFactory.GetUnitType(name);
    AUnit* unit = type == 0 ? 0 : m_oUnitFactory.CreateUnit(*type);
    if (unit)
    {
        AUnit::m_pUnitManager = this;
        unit->m_uiUID = m_uiNextUID++;
        m_oUIDMap.Store(*unit, unit->m_oProxy);
        m_oUnitList.InsertTail(unit);
        if (!unit->OnCreate())
        {
            delete m_oUnitList.Remove(unit);
            return 0;
        }
        if ((unit->m_uiUnitFlags & AUnit::UNITFLAG_HASHING) && unit->m_pSteer)
        {
            m_oUnitHash.UnitHash(*unit, unit->IsHashException());
        }
        m_oBeenCreated.Set(name, true);
        AttemptFastLookupInsert(*unit);
    }
    return unit;
}
