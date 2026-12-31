// ARoadSegment: choosing one of the units on it; calls the functions of ARoadSegmentUsers.cpp out of line.
#include "AUnitManager.h"
#include "ARoadSegment.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "AUnit.h"
#include "AVisitorInterface.h"
#include "TNewDelete.h"

ARoadSegment::~ARoadSegment()
{
    EjectAllUsers();
    AParkManager::GetTerrain()->DestroyDecal(m_pDecal);
    m_oNotifyUnits.DeleteAll();
}

AUnit* ARoadSegment::ChooseUnitOnSegment() const
{
    if (IsEmpty())
    {
        return 0;
    }
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > units;
    AUnitManager::GetUnitManager()->FindUnitsOnRoadSegment(*this, units);
    AUnit* unit = GetRandomUnitFromList(units);
    units.DeleteAll();
    return unit;
}

// One visitor dies and the others on the segment panic.
AVisitorInterface* ARoadSegment::ChooseVisitorToDieOnSegment(AUnit* killer) const
{
    if (IsEmpty())
    {
        return 0;
    }
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > units;
    AUnitManager::GetUnitManager()->FindUnitsOnRoadSegment(*this, units);
    CullNonVisitorsFromList(units);
    AVisitorInterface* visitor = static_cast<AVisitorInterface*>(GetRandomUnitFromList(units));
    for (Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = units.Begin(); it != Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator(units.End()); ++it)
    {
        if (it->GetObject() != visitor)
        {
            static_cast<AVisitorInterface*>(it->GetObject())->MakePanic(0);
        }
    }
    if (visitor)
    {
        visitor->ChooseUnitToDie(killer);
    }
    units.DeleteAll();
    return visitor;
}
