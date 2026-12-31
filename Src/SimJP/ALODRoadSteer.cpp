// ALODRoadSteer: reduced-detail steering that follows the road network.
#include "ALODRoadSteer.h"
#include "AAnimatableObject.h"
#include "AUnitStaff.h"
#include "AActiveUnit.h"
#include "ASimJPTerrain.h"
#include "ARoadPoint.h"
#include "ARoadPath.h"
#include "AUnitManager.h"
#include "ASaveData.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "TNewDelete.h"
#include "AUnit.h"
#include "ARoadSegment.h"
#include "ASteerInteractions.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ALODRoadSteer)

ALODRoadSteer::ALODRoadSteer()
    : m_pRoadSegment(0),
      m_pRoadPoint(0),
      m_pKinematics(0),
      m_pRoadPath(0),
      m_ucFlags(0),
      m_pSteerInteraction(0)
{
}

AUnit* ALODRoadSteer::GetTargetedUnit() const
{
    return m_oTargetUnit.Get() == 0 ? 0 : m_oTargetUnit.Get()->GetUnit();
}

ASteerInteraction* ALODRoadSteer::GetCurrentSteerInteraction()
{
    return m_pSteerInteraction;
}

bool ALODRoadSteer::DoesSupportSteerInteraction()
{
    return true;
}

void ALODRoadSteer::PostDeserialiseLink()
{
}

bool ALODRoadSteer::Imp_HasArrived() const
{
    return HasArrivedFlag() && IsFreeOfInteraction();
}

const ARoadPoint* ALODRoadSteer::Imp_GetNextRoadPoint() const
{
    if (m_pRoadPoint != 0 && m_pRoadSegment != 0)
    {
        return m_pRoadSegment->GetOtherEnd(m_pRoadPoint);
    }
    return 0;
}

const ARoadSegment* ALODRoadSteer::Imp_GetCurrentRoadSegment() const
{
    return m_pRoadSegment;
}

const ARoadPoint* ALODRoadSteer::Imp_GetCurrentRoadPoint() const
{
    return m_pRoadPoint;
}

void ALODRoadSteer::Imp_SetFacing(const Toshi::TVector3& facing)
{
    m_pKinematics->SetFacing(facing);
}

bool ALODRoadSteer::Imp_Command_ConnectToRoadNetwork(ARoadPoint& roadPoint)
{
    m_pRoadPoint = &roadPoint;
    SeekRoadPoint(roadPoint);
    return true;
}

int ALODRoadSteer::Imp_GetMaxLOD() const
{
    return ms_iMaxLOD;
}

bool ALODRoadSteer::Imp_IsOnRoadSegment(const ARoadSegment& roadSegment) const
{
    return &roadSegment == m_pRoadSegment;
}

void ALODRoadSteer::Imp_StopSteeringEffect()
{
}

void ALODRoadSteer::Imp_StartSteeringEffect()
{
}

float ALODRoadSteer::Imp_GetCollisionRadius()
{
    return GetTraits().m_unk04;
}

void ALODRoadSteer::Imp_Draw()
{
}

bool ALODRoadSteer::Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_FaceDirection(const Toshi::TVector3&)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool ALODRoadSteer::Imp_Command_None()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_StandStill()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SeekRandomly()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_WanderLines()
{
    return false;
}

bool ALODRoadSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*)
{
    return false;
}

const Toshi::TClass* ALODRoadSteer::GetKinematicsClassForLod(int lod)
{
    if (lod == 0)
    {
        return &scm_rKinematicsLOD_0;
    }
    return &scm_rKinematicsLOD_1;
}

void ALODRoadSteer::DecrementSegmentPopulation(ARoadSegment* segment)
{
    if (!(m_pUnitProxy.Get()->m_pUnit->m_uiUnitFlags & 0x4000))
        segment->m_ucUserCount--;
}

void ALODRoadSteer::IncrementSegmentPopulation(ARoadSegment* segment)
{
    if (!(m_pUnitProxy.Get()->m_pUnit->m_uiUnitFlags & 0x4000))
        segment->m_ucUserCount++;
}

ASteerKinematics* ALODRoadSteer::GetSteerKinematics()
{
    return m_pKinematics;
}

bool ALODRoadSteer::AssignSteerInteraction(ASteerInteraction* interaction)
{
    // only one interaction at a time
    if (!m_pSteerInteraction.IsValid())
    {
        m_pSteerInteraction = interaction;
        return true;
    }
    return false;
}

bool ALODRoadSteer::Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod)
{
    m_pRoadSegment = 0;
    m_pRoadPoint = 0;
    m_pKinematics = 0;
    m_pRoadPath = 0;
    m_oTargetUnit = 0;
    m_ucFlags = 0;
    m_pKinematics = static_cast<ASteerKinematics*>(GetKinematicsClassForLod(lod)->CreateObject());
    return m_pKinematics->Create(position, Toshi::TVector3::VEC_POSX, GetTraits(), 0.0f);
}

bool ALODRoadSteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    ARoadNetwork* roadNetwork = AParkManager::GetRoadNetwork();
    ASteer::Serialise(data, unit, version);
    SerialiseKinematics(data);
    m_ucFlags &= 0x83;
    if (m_pRoadPoint)
    {
        m_ucFlags |= 4;
    }
    if (m_pRoadSegment)
    {
        m_ucFlags |= 8;
    }
    if (m_pRoadPath)
    {
        m_ucFlags |= 0x10;
    }
    if (GetTargetedUnit())
    {
        m_ucFlags |= 0x20;
    }
    if (m_pSteerInteraction)
    {
        m_ucFlags |= 0x40;
    }
    data.PutValue("Flags", m_ucFlags);
    if (m_ucFlags & 4)
    {
        roadNetwork->SerialiseRoadPointPtr(data, m_pRoadPoint);
    }
    if (m_ucFlags & 8)
    {
        roadNetwork->SerialiseRoadPointPtr(data, m_pRoadSegment->GetOtherEnd(m_pRoadPoint));
    }
    if (m_ucFlags & 0x10)
    {
        data.f635440(m_pRoadPath);
    }
    if (m_ucFlags & 0x20)
    {
        AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_oTargetUnit);
    }
    return true;
}

bool ALODRoadSteer::Imp_Create(ASteer& steer, int lod)
{
    m_pRoadPoint = steer.GetCurrentRoadPoint();
    ValidateLOD(lod);
    m_pKinematics = static_cast<ASteerKinematics*>((lod == 0 ? scm_rKinematicsLOD_0 : scm_rKinematicsLOD_1).CreateObject());
    bool created = true;
    created &= m_pKinematics->Create(steer);
    m_pKinematics->SetPinnedPosition(false);
    m_pKinematics->SetLockToGround(true);
    Toshi::TVector3 position = m_pKinematics->GetPosition();
    AParkManager::GetTerrain()->SafeGetHeight(position);
    m_pKinematics->SetPosition(position);
    AActiveUnit* unit = static_cast<AActiveUnit*>(m_pUnitProxy->GetUnit());
    unit->SetToAutoWalkMode(static_cast<AVisibleUnit::SetModeType>(1));
    Arrive();
    return created;
}

void ALODRoadSteer::PathBroken(bool silent)
{
    Arrive();
    if (!silent)
    {
        AUnit* unit = m_pUnitProxy->GetUnit();
        if (unit->IsStaff())
        {
            static_cast<AUnitStaff*>(unit)->OrdersBroken();
        }
    }
}

ALODRoadSteer::~ALODRoadSteer()
{
    if (m_pRoadSegment != 0)
    {
        DecrementSegmentPopulation(m_pRoadSegment);
        m_pRoadSegment = 0;
    }
    if (m_pRoadPath != 0)
    {
        delete m_pRoadPath;
        m_pRoadPath = 0;
    }
    m_pRoadPoint = 0;
    if (m_pSteerInteraction != 0)
    {
        m_pSteerInteraction->CancelInteraction(this);
        static_cast<AActiveUnit&>(GetParentUnit()).GetAnimatableObject()->SetAutoBlend(true);
    }
    if (m_pKinematics != 0)
    {
        delete m_pKinematics;
    }
}
