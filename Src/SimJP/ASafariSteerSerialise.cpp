// ASafariSteer: saving and loading.
#include "ASafariSteer.h"
#include "ASaveData.h"
#include "AUnitFactoryUnitType.h"

bool ASafariSteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    ASteer::Serialise(data, unit, version);
    data.PutValue("Pos", m_oPosition);
    data.PutValue("Facing", m_oFacing);
    data.PutValue("C_Grad", m_fCGrad);
    data.PutValue("m_fGrip", m_fTraction);
    data.PutValue("D_Facing", m_oDFacing);
    data.PutValue("D_Pos", m_oDesiredPosition);
    data.PutValue("AngSpeed", m_fAngularVelocity);
    data.PutValue("LastAngSpeed", m_fLastAngSpeed);
    data.PutValue("Vel", m_fSpeed);
    data.PutValue("Ride_Complete", m_bRideComplete);
    data.PutValue("RestPos", m_oRestPoint);
    data.PutValue("SteerState", m_iSteerState);
    data.PutValue("AvoidState", m_iAvoidState);
    data.PutValue("Flags16", m_uiFlags);
    data.PutValue("DoSteer", m_bSteeringEffect);
    data.PutValue("ReachedDest", m_bAtDesiredPosition);
    data.PutValue("CurrentWaypoint", m_iPointIndex);
    data.PutValue("m_vSourceWaypoint", m_vSourceWaypoint);
    data.PutValue("m_vDestWaypoint", m_vDestWaypoint);
    data.PutValue("m_vSteeringFacing", m_vSteeringFacing);
    data.PutValue("m_fFuelLeft_AmpHours", m_fFuel);
    data.PutValue("m_fFuelSize_AmpHours", m_fMaxFuel);
    data.PutValue("m_fGarageDoorWaitTime", m_fGarageDoorWaitTime);
    data.PutValue("m_bDepotDoorOpen", m_bDepotDoorOpen);
    return true;
}

bool ASafariSteer::Deserialise(ASaveData& data, AUnit& unit, int version)
{
    ASteer::Deserialise(data, unit, version);
    bool created = Imp_Create(*unit.GetUnitSteerTraits(), Toshi::TVector3::VEC_ZERO, 0);
    data.GetValue("Pos", m_oPosition);
    data.GetValue("Facing", m_oFacing);
    data.GetValue("C_Grad", m_fCGrad);
    data.GetValue("m_fGrip", m_fTraction);
    data.GetValue("D_Facing", m_oDFacing);
    data.GetValue("D_Pos", m_oDesiredPosition);
    data.GetValue("AngSpeed", m_fAngularVelocity);
    data.GetValue("LastAngSpeed", m_fLastAngSpeed);
    data.GetValue("Vel", m_fSpeed);
    data.GetValue("Ride_Complete", m_bRideComplete);
    data.GetValue("RestPos", m_oRestPoint);
    data.GetValue("SteerState", m_iSteerState);
    data.GetValue("AvoidState", m_iAvoidState);
    if (data.GetClassVersionMinor(m_sClass) > 0)
    {
        data.GetValue("Flags16", m_uiFlags);
    }
    else
    {
        unsigned char flags;
        data.GetValue("Flags", flags);
        m_uiFlags = flags;
    }
    data.GetValue("DoSteer", m_bSteeringEffect);
    data.GetValue("ReachedDest", m_bAtDesiredPosition);
    data.GetValue("CurrentWaypoint", m_iPointIndex);
    data.GetValue("m_vSourceWaypoint", m_vSourceWaypoint);
    data.GetValue("m_vDestWaypoint", m_vDestWaypoint);
    data.GetValue("m_vSteeringFacing", m_vSteeringFacing);
    data.GetValue("m_fFuelLeft_AmpHours", m_fFuel);
    data.GetValue("m_fFuelSize_AmpHours", m_fMaxFuel);
    if (data.GetClassVersionMinor(m_sClass) <= 1)
    {
        // values that later versions no longer have
        bool givingWay;
        data.GetValue("m_bGivingWayToOtherVehicle", givingWay);
        int state;
        data.GetValue("m_iState", state);
        Toshi::TVector2 point;
        data.GetValue("m_vGateEntryPoint", point);
        data.GetValue("m_vGateExitPoint", point);
        data.GetValue("m_vStartPosition", point);
    }
    data.GetValue("m_fGarageDoorWaitTime", m_fGarageDoorWaitTime);
    data.GetValue("m_bDepotDoorOpen", m_bDepotDoorOpen);
    m_pTraits = const_cast<ASteerTraits*>(unit.GetTypeInfo()->GetSteerTraits());
    return created;
}
