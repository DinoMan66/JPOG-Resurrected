// AUnitStaff: a fired staff member leaves the park.
#include "AUnitStaff.h"

void AUnitStaff::StaffFiredByDepot()
{
    UnitExitPark();
}

void AUnitStaff::FireStaff()
{
    StaffFiredByDepot();
}

void AUnitStaff::SetDepot(AUnit* depot)
{
    if (depot)
    {
        m_oDepotProxy = depot->m_oProxy;
    }
    else
    {
        m_oDepotProxy = 0;
    }
}
