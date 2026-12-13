// AUnitStaff: the base of the staff units (rangers, helicopters, jeeps).
#include "AUnitStaff.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitStaff)

bool AUnitStaff::IsSerialiseable()
{
    return true;
}

const AServiceTarget* AUnitStaff::GetCurrentServiceTarget()
{
    return 0;
}

void AUnitStaff::CmdRemoveUserControl()
{
}

bool AUnitStaff::CmdRequestUserControl()
{
    return false;
}

bool AUnitStaff::UserHasControl() const
{
    return false;
}

bool AUnitStaff::IsUserControlAllowed() const
{
    return false;
}

void AUnitStaff::AllowUserControl(bool allow)
{
}

bool AUnitStaff::CmdCrashBalloon()
{
    return false;
}

AUnit* AUnitStaff::GetDepot()
{
    if (m_pDepotProxy != 0)
    {
        return m_pDepotProxy->m_pUnit;
    }
    return 0;
}

void AUnitStaff::GetSceneGraphType(bool& shadowing, int& group)
{
    shadowing = false;
    group = 0;
}

void AUnitStaff::HaveCleanedBuilding(AUnitBuilding* building, float amount)
{
}

void AUnitStaff::OrdersBroken()
{
}

void AUnitStaff::CmdLand(const AUnitBuilding& building)
{
}

void AUnitStaff::CmdGoTo(const Toshi::TVector3& point)
{
}

void AUnitStaff::CmdIncomingVisitors()
{
}

AUnitOrders* __stdcall AUnitStaff::StaticGetOrders()
{
    return AUnit::StaticGetOrders();
}
