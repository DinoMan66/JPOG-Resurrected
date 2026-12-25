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
    return !m_oDepotProxy.IsValid() ? 0 : m_oDepotProxy->GetUnit();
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


void AUnitStaff::OnDestroy()
{
    AVisibleUnit::OnDestroy();
}

void AUnitStaff::JumpToDepot()
{
    if (m_oDepotProxy.IsValid() && m_oDepotProxy->m_pUnit)
    {
        AUnit* depot = AUnit::GetUnitFromProxy(m_oDepotProxy);
        if (depot)
        {
            depot->TransferControlJumpToUnit();
        }
    }
}
