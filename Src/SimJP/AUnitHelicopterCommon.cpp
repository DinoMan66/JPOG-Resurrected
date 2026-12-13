// AUnitHelicopterCommon: the helicopter behaviour shared by the player helicopters.
#include "AUnitHelicopterCommon.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitHelicopterCommon)

bool AUnitHelicopterCommon::Imp_IsOrderAllowed_JumpToDinoVetDepot()
{
    return false;
}

bool AUnitHelicopterCommon::Imp_IsOrderAllowed_JumpToRangerDepot()
{
    return false;
}

bool AUnitHelicopterCommon::Imp_ExecuteOrder_FlyControlOrder()
{
    return false;
}

AAccessorTable* AUnitHelicopterCommon::StaticGetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b7810);
}

AAccessorTable* AUnitHelicopterCommon::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b7810);
}

bool AUnitHelicopterCommon::IsBusy() const
{
    return m_bBusy;
}

void AUnitHelicopterCommon::ClearBusyFlag()
{
    m_bBusy = false;
}

void AUnitHelicopterCommon::SetBusyFlag()
{
    m_bBusy = true;
}

int AUnitHelicopterCommon::GetDefaultItemCount(ItemType type) const
{
    return m_aiDefaultItemCount[type];
}

void AUnitHelicopterCommon::SetDefaultItemCount(ItemType type, int count)
{
    if (count != m_aiDefaultItemCount[type])
    {
        m_aiItemCount[type] = count;
        m_aiDefaultItemCount[type] = count;
    }
}

int AUnitHelicopterCommon::GetItemCount(ItemType type) const
{
    return m_aiItemCount[type];
}

void AUnitHelicopterCommon::SetItemCount(ItemType type, int count)
{
    m_aiItemCount[type] = count;
}

bool AUnitHelicopterCommon::IsMaintenanceNeeded() const
{
    return m_bDepotNeedsMaintenance;
}

const AServiceTarget* AUnitHelicopterCommon::GetCurrentServiceTarget()
{
    return m_pServiceTarget;
}

void AUnitHelicopterCommon::OrdersBroken()
{
    m_unk124 = false;
    m_pServiceTarget = 0;
    m_unk110 = false;
    m_iControlState = 0;
}

bool AUnitHelicopterCommon::UserHasControl() const
{
    return m_iControlState == 2;
}

void AUnitHelicopterCommon::SetDepotNeedsMaintenance(bool needed)
{
    m_bDepotNeedsMaintenance = needed;
}

bool AUnitHelicopterCommon::IsMiniGameRefuelingFinished() const
{
    return m_bMiniGameRefuelingFinished;
}

bool AUnitHelicopterCommon::IsMiniGameRefueling() const
{
    return m_bMiniGameRefueling;
}

bool AUnitHelicopterCommon::IsRescuingVisitor()
{
    return false;
}

void AUnitHelicopterCommon::CmdMiniGameDropArtifact(const Toshi::TVector3& point, int artifact)
{
}

void AUnitHelicopterCommon::CmdMiniGameRescueUnit(AUnit* unit)
{
}

void AUnitHelicopterCommon::CmdMiniGameGotoPosition(const Toshi::TVector3& point)
{
}

void AUnitHelicopterCommon::CmdMiniGameGotoUnit(AUnit* unit)
{
}

void AUnitHelicopterCommon::CmdRemoveUserControl()
{
    m_unk110 = false;
    ClearBusyFlag();
    m_iControlState = 0;
}

void AUnitHelicopterCommon::ArrivalNotification()
{
    AUnitHelicopter::ArrivalNotification();
    m_iControlState = 0;
}

void AUnitHelicopterCommon::CmdIslandArrival(float time)
{
    f4d29a0();
    m_iControlState = 1;
    AUnitHelicopter::CmdIslandArrival(time);
}

bool AUnitHelicopterCommon::IsOrderAllowed_Info()
{
    return true;
}

bool AUnitHelicopterCommon::ExecuteOrder_JumpToDinoVetDepot()
{
    f4d49b0();
    return true;
}

bool AUnitHelicopterCommon::ExecuteOrder_JumpToRangerDepot()
{
    f4d49b0();
    return true;
}
