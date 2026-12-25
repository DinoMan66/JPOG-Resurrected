// ASteerKinematics2D: saving and loading.
#include "ASteerKinematics2D.h"
#include "ASaveData.h"

bool ASteerKinematics2D::Serialise(ASaveData& data)
{
    ASteerKinematics::Serialise(data);
    data.PutValue("Position", m_oPosition);
    data.PutValue("Facing", m_oFacing);
    data.PutValue("Speed", m_fSpeed);
    data.PutValue("DesiredSpeed", m_fDesiredSpeed);
    data.PutValue("DesiredFacing", m_oDesiredMovementDir);
    data.PutValue("RemainingDelta", m_fRemainingDelta);
    data.PutValue("Flags", m_ucFlags);
    data.PutValue("SeekOffset", m_fSeekOffset);
    data.PutValue("SeekTarget", m_oSeekTarget);
    return true;
}

bool ASteerKinematics2D::Deserialise(ASaveData& data, const ASteerTraits& traits)
{
    ASteerKinematics::Deserialise(data, traits);
    data.GetValue("Position", m_oPosition);
    data.GetValue("Facing", m_oFacing);
    data.GetValue("Speed", m_fSpeed);
    data.GetValue("DesiredSpeed", m_fDesiredSpeed);
    data.GetValue("DesiredFacing", m_oDesiredMovementDir);
    data.GetValue("RemainingDelta", m_fRemainingDelta);
    data.GetValue("Flags", m_ucFlags);
    data.GetValue("SeekOffset", m_fSeekOffset);
    data.GetValue("SeekTarget", m_oSeekTarget);
    return true;
}

bool ASteerKinematics2D::IsFacingAtDesiredFacing()
{
    return Toshi::TVector3::DotProduct(m_oDesiredMovementDir, m_oFacing) > 0.95f;
}
