// ACreatureSteer: targets and movement on foot.
#include "ACreatureSteer.h"
#include "AActiveUnit.h"
#include "ASteerManager.h"
#include "AUnit.h"
#include "TNewDelete.h"
#include "AActionPoint.h"

ACreatureSteer::ACreatureSteer()
    : m_eVehicleType(static_cast<ASteerType>(0)), m_fPathStraightening(0.0f), m_fPlanStraightening(0.5f), m_fFieldWeight(3.0f),
      m_fTurnSpeedDampener(0.0f), m_fNHRMin(0.0f), m_uiLevel(0), m_unk54(0), m_pTraits(0), m_unkA0(Toshi::TVector3::VEC_ZERO),
      m_uiSteerFlags(0), m_ucObstructFlags(0)
{
}

ACreatureSteer::~ACreatureSteer()
{
    DiscardCurrentPath();
}

bool ACreatureSteer::ProcessSeekUnit(Toshi::TVector3& force, float deltaTime)
{
    AUnit* target = m_oTargetUnit->m_pUnit;
    if (target)
    {
        Toshi::TVector2 point(target->GetSteer().GetPosition().x, target->GetSteer().GetPosition().z);
        if (ProcessSeekPoint(point, force, deltaTime) && (m_uiSteerFlags & 0x10) == 0)
        {
            m_iSteerState = 3;
            m_uiSteerFlags |= 4;
            return true;
        }
        return false;
    }
    m_iSteerState = 3;
    return false;
}

bool ACreatureSteer::ProcessStationary(Toshi::TVector3& force)
{
    m_uiSteerFlags |= 0x84;
    force = GetFacingDir();
    m_unkAC = 0.0f;
    return false;
}

bool ACreatureSteer::GetTargetCoordinates(unsigned short& x, unsigned short& z)
{
    bool found = false;
    for (Toshi::TNodeList<APathElement>::Iterator it = m_oPath.Begin(); it != m_oPath.End(); ++it)
    {
        x = it->m_usX;
        z = it->m_usZ;
        found = true;
    }
    return found;
}

void ACreatureSteer::PredictFuturePosition(float time, Toshi::TVector3& position)
{
    Toshi::TVector2 offset;
    offset = m_oFacing * (time * m_fSpeed);
    Toshi::TVector2::AddXZ(position, m_oPosition, offset);
}

void ACreatureSteer::GetVelocity(Toshi::TVector3& velocity)
{
    velocity = (m_oFacing * m_fSpeed).GetVector3XZ();
}

void ACreatureSteer::SetSteerStuck()
{
    if ((m_uiSteerFlags & 0x20000) == 0)
    {
        static_cast<AActiveUnit*>(m_pUnitProxy->m_pUnit)->SetUnitStuck(true);
        m_uiSteerFlags |= 0x20000;
    }
}

bool ACreatureSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3& position, const Toshi::TVector3* facing)
{
    if ((m_uiSteerFlags & 1) == 0)
    {
        return false;
    }
    if (!SetSeekPoint(position, facing))
    {
        return false;
    }
    ResetCommandFlags();
    if (facing)
    {
        m_oTargetFacing = *facing;
        m_uiSteerFlags |= 8;
    }
    m_iSteerState = 1;
    return true;
}

bool ACreatureSteer::Imp_Command_WanderPathfindingSpecific()
{
    ResetCommandFlags();
    Toshi::TVector2 point;
    if (ASteerManager::GetSteerManager()->GetRandomRangePoint(point, m_oPosition, 60.0f, m_uiLevel, false))
    {
        m_oTargetPosition = point.GetVector3XZ();
        m_iSteerState = 10;
        return true;
    }
    m_iSteerState = 3;
    return false;
}

bool ACreatureSteer::Imp_Command_FaceDirection(const Toshi::TVector3& direction)
{
    m_iSteerState = 8;
    ResetCommandFlags();
    m_oTargetFacing = direction;
    m_oTargetFacing.y = 0.0f;
    m_oTargetFacing.Normalise();
    return true;
}

bool ACreatureSteer::Imp_SetPosition(const Toshi::TVector3& position)
{
    ASteerManager::GetSteerManager()->DiscardPath(&m_oPath);
    m_oPosition = position;
    m_oPreviousPosition = m_oPosition;
    return true;
}

bool ACreatureSteer::SetSeekPoint(const Toshi::TVector3& position, const Toshi::TVector3* facing)
{
    Toshi::TVector2 point(position.x, position.z);
    if ((m_uiSteerFlags & 0x4000) != 0 || ASteerManager::GetSteerManager()->IsPassable(point, m_uiLevel))
    {
        m_oTargetPosition = position;
        m_uiSteerFlags &= ~4;
        return true;
    }
    return false;
}

bool ACreatureSteer::Imp_Command_SetTargetUnit(AUnit& unit, bool avoid, bool follow, bool run)
{
    if (SetSeekPoint(unit.GetSteer().GetPosition(), 0))
    {
        m_oTargetUnit = unit.m_oProxy;
        m_iSteerState = 4;
        ResetCommandFlags();
        if (avoid)
        {
            m_uiSteerFlags |= 8;
        }
        else
        {
            m_uiSteerFlags &= ~8;
        }
        if (follow)
        {
            m_uiSteerFlags |= 0x10;
        }
        else
        {
            m_uiSteerFlags &= ~0x10;
        }
        if (run)
        {
            m_uiSteerFlags |= 0x800;
        }
        else
        {
            m_uiSteerFlags &= ~0x800;
        }
        return true;
    }
    return false;
}

bool ACreatureSteer::Imp_Command_SeekActionPoint(const AUnit& unit, const AActionPoint& actionPoint, bool run)
{
    m_oTargetUnit = unit.m_oProxy;
    m_pActionPoint = &actionPoint;
    m_iSteerState = 6;
    ResetCommandFlags();
    m_uiSteerFlags |= 0x800;
    m_oTargetPosition = unit.m_pSteer->GetPosition();
    m_oTargetPosition.Add(actionPoint.GetRelativePos());
    return SetSeekPoint(m_oTargetPosition, 0) ? true : false;
}
