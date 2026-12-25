// ARoadSegment: the units on the segment.
#include "AUnitManager.h"
#include "ARoadSegment.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "AUnit.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void ARoadSegment::AddNotifyUnit(const AUnit& unit)
{
    Toshi::TManagedPtr<AUnitProxy> proxy = unit.m_oProxy;
    m_oNotifyUnits.InsertTail(new AUnitProxyNode(proxy));
}

// Tells the steering of every unit that the segment goes away
void ARoadSegment::EjectAllUsers()
{
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING))
        {
            it->GetSteer().Imp_RoadSegmentInvalidated(this);
        }
    }
}

AUnit* ARoadSegment::GetRandomUnitFromList(const Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& units) const
{
    int index = g_oTheApp.GetRootTask()->GetRandom().GetInt(units.Count());
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = units.Begin();
    for (int i = 0; i < index; i++)
    {
        ++it;
    }
    return it->GetObject();
}
