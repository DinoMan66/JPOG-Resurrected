// AUnitHelicopter: the passengers.
#include "AUnitHelicopter.h"
#include "ASteer.h"
#include "TNewDelete.h"

bool AUnitHelicopter::AddPassenger(const Toshi::TManagedPtr<AUnitProxy>& passenger)
{
    bool added = false;
    AUnit* unit = passenger.Get() == 0 ? 0 : passenger->GetUnit();
    if (unit && m_aoPassengers.m_count < m_iMaxPassengers)
    {
        m_aoPassengers.Add(passenger);
        if ((unit->GetUnitFlags() & 0x8000) && !unit->IsUnitDead())
        {
            static_cast<AVisibleUnit*>(unit)->SetVisible(false);
            static_cast<AVisibleUnit*>(unit)->SetMovement(false);
            unit->GetSteer().Imp_Command_DisconnectFromRoadNetwork();
        }
        added = true;
    }
    return added;
}

void AUnitHelicopter::RemovePassenger(const Toshi::TManagedPtr<AUnitProxy>& passenger)
{
    Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoPassengers.FindUnsorted(passenger);
    if (it.m_index != -1)
    {
        m_aoPassengers.Remove(it.m_index);
    }
}

void AUnitHelicopter::UpdatePassengers() const
{
    Toshi::TVector3 position = m_pSteer->GetPosition();
    Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >& passengers = const_cast<AUnitHelicopter*>(this)->m_aoPassengers;
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = passengers.Begin(); it != passengers.End(); ++it)
    {
        AUnit* unit = (*it).Get() == 0 ? 0 : (*it)->GetUnit();
        if (unit && (unit->GetUnitFlags() & 0x8000))
        {
            unit->GetSteer().SetPosition(position);
        }
    }
}

void AUnitHelicopter::DestroyAllPassengers()
{
    Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoPassengers.Begin();
    while (m_aoPassengers.m_count != 0)
    {
        AUnit* unit = m_aoPassengers.m_data[0].Get() == 0 ? 0 : m_aoPassengers.m_data[0]->GetUnit();
        RemovePassenger(m_aoPassengers.m_data[0]);
        if (unit)
        {
            unit->UnitExitPark();
        }
    }
}
