// AAirSteer: saving and loading.
#include "AAirSteer.h"
#include "ASaveData.h"
#include "TSystem.h"
#include "AUnitFactoryUnitType.h"

bool AAirSteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    ASteer::Serialise(data, unit, version);
    data.StartSubSection("AAirSteer");
    data.PutValue("ForceAccum", m_oForce);
    data.PutValue("RotationAccum", m_oRotationAccum);
    data.PutValue("RotationalVelocity", m_oRotationalVelocity);
    data.PutValue("Position", m_oPosition);
    data.PutValue("Facing", m_oFacing);
    data.PutValue("Velocity", m_oVelocity);
    data.PutValue("MovementDir", m_oMovementDir);
    data.PutValue("ActualTranslateControl", m_oActualTranslateControl);
    data.PutValue("MaxForceForwards", m_fMaxForceForwards);
    data.PutValue("MaxForceRight", m_fMaxForceRight);
    data.PutValue("MaxForceUp", m_fMaxForceUp);
    data.PutValue("MaxForceDown", m_fMaxForceDown);
    data.PutValue("MaxAccelPosRot", m_fMaxAccelPosRot);
    data.PutValue("MaxAccelNegRot", m_fMaxAccelNegRot);
    data.PutValue("ElevateArrivalUp", m_fElevateArrivalUp);
    data.PutValue("ElevateArrivalDown", m_fElevateArrivalDown);
    data.PutValue("HashRadius", m_fHashRadius);
    data.PutValue("HandleArrival", m_bHandleArrival);
    data.PutValue("ArrivalTarget", m_oArrivalTarget);
    data.PutValue("ArrivalDist", m_fArrivalDist);
    data.PutValue("ArrivalComplete", m_bArrivalComplete);
    data.PutValue("HandleRotationalArrival", m_bRotationArrival);
    data.PutValue("RotationArrivalTarget", m_oRotationArrivalDir);
    data.PutValue("RotationArrivalDist", m_fRotationArrivalTime);
    data.PutValue("HardCollisions", m_bHardCollisions);
    data.PutValue("ArrivalTimeOut", m_fUnk25C);
    data.PutValue("ArrivalTimeOutAccum", m_fUnk260);
    data.EndSubSection("AAirSteer");
    return true;
}

bool AAirSteer::Deserialise(ASaveData& data, AUnit& unit, int version)
{
    // the traits of the unit type replace the saved ones
    float value;
    ASteer::Deserialise(data, unit, version);
    Imp_Create(*unit.GetUnitSteerTraits(), Toshi::TVector3::VEC_ZERO, version);
    data.StartSubSection("AAirSteer");
    data.GetValue("ForceAccum", m_oForce);
    data.GetValue("RotationAccum", m_oRotationAccum);
    data.GetValue("RotationalVelocity", m_oRotationalVelocity);
    data.GetValue("Position", m_oPosition);
    data.GetValue("Facing", m_oFacing);
    data.GetValue("Velocity", m_oVelocity);
    data.GetValue("MovementDir", m_oMovementDir);
    data.GetValue("ActualTranslateControl", m_oActualTranslateControl);
    data.GetValue("MaxForceForwards", value);
    data.GetValue("MaxForceRight", value);
    data.GetValue("MaxForceUp", value);
    data.GetValue("MaxForceDown", value);
    data.GetValue("MaxAccelPosRot", value);
    data.GetValue("MaxAccelNegRot", value);
    data.GetValue("ElevateArrivalUp", value);
    data.GetValue("ElevateArrivalDown", value);
    m_iNumAvoidedUnits = 0;
    data.GetValue("HashRadius", m_fHashRadius);
    Toshi::TSystem::MemCopy(&m_oTraits, unit.GetTypeInfo()->GetSteerTraits(), sizeof(ASteerTraits));
    data.GetValue("HandleArrival", m_bHandleArrival);
    data.GetValue("ArrivalTarget", m_oArrivalTarget);
    data.GetValue("ArrivalDist", m_fArrivalDist);
    data.GetValue("ArrivalComplete", m_bArrivalComplete);
    data.GetValue("HandleRotationalArrival", m_bRotationArrival);
    data.GetValue("RotationArrivalTarget", m_oRotationArrivalDir);
    data.GetValue("RotationArrivalDist", m_fRotationArrivalTime);
    data.GetValue("HardCollisions", m_bHardCollisions);
    m_bUnk251 = false;
    m_unk254 = 0.0f;
    if (data.GetClassVersionMajor(m_sClass) >= 2)
    {
        data.GetValue("ArrivalTimeOut", m_fUnk25C);
        data.GetValue("ArrivalTimeOutAccum", m_fUnk260);
    }
    data.EndSubSection("AAirSteer");
    return true;
}
