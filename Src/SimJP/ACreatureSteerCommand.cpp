// ACreatureSteer: the direction that the present command asks for.
#include "ACreatureSteer.h"
#include "TMath.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"

extern "C" double __cdecl sqrt(double value);

void ACreatureSteer::GetCommandDir(Toshi::TVector3& direction, float deltaTime)
{
    bool flocking = true;
    switch (m_iSteerState)
    {
    case 1:
        {
            Toshi::TVector2 point(m_oTargetPosition.x, m_oTargetPosition.z);
            if (ProcessSeekPoint(point, direction, deltaTime) && !(m_uiSteerFlags & 0x10))
            {
                m_iSteerState = 3;
                m_uiSteerFlags |= 4;
            }
        }
        break;
    case 3:
        ProcessStationary(direction);
        flocking = false;
        break;
    case 4:
        ProcessSeekUnit(direction, deltaTime);
        break;
    case 5:
        ProcessAvoidUnit(direction, deltaTime);
        flocking = false;
        break;
    case 8:
        ProcessFaceDirection(direction);
        break;
    case 9:
        ProcessPushed(direction, deltaTime);
        flocking = false;
        break;
    case 10:
        {
            Toshi::TVector2 point(m_oTargetPosition.x, m_oTargetPosition.z);
            if (ProcessSeekPoint(point, direction, deltaTime))
            {
                m_iSteerState = 3;
                m_uiSteerFlags |= 4;
            }
        }
        break;
    }
    if (flocking == true && m_unk54 == 2)
    {
        GetFlockImpulses(direction);
    }
}

void ACreatureSteer::HardAvoidObject(ASteerManager& steerManager, ASteer& steer, float deltaTime)
{
    if (!steer.IsAvoidanceSteer())
    {
        return;
    }
    int type = steer.GetVehicleType();
    if (m_eVehicleType == 0 && type == 0)
    {
        HardAvoidSphereSphere(m_pTraits->m_unk04, steer, steer.GetTraits().m_unk04);
    }
    else if (m_eVehicleType == 0 && type == 1)
    {
        HardAvoidSphereCapsule(m_pTraits->m_unk04, steer, steer.GetTraits().m_unk04, steer.GetTraits().m_unk08);
    }
    else if (m_eVehicleType == 1)
    {
        // a capsule does not avoid a sphere
        if (type == 0)
        {
            return;
        }
        if (type == 1)
        {
            HardAvoidSphereSphere(m_pTraits->m_unk04 + m_pTraits->m_unk08, steer, steer.GetTraits().m_unk04 + steer.GetTraits().m_unk08);
        }
    }
}

// The push is horizontal: its length becomes the speed and its direction the facing
bool ACreatureSteer::Imp_Command_SetPushed(const Toshi::TVector3& push, float time)
{
    m_iSteerState = 9;
    ResetCommandFlags();
    Toshi::TVector3 direction = push;
    direction.y = 0.0f;
    float speed = direction.Magnitude();
    direction.Normalise();
    static_cast<AActiveUnit*>(m_pUnitProxy->m_pUnit)->GetAnimatableObject()->SetFacingLock(true);
    Toshi::TVector2 facing(direction.x, direction.z);
    m_oFacing = facing;
    m_oDesiredFacing = facing;
    m_fDesiredSpeed = speed;
    m_fSpeed = speed;
    m_fPushTime = time;
    return true;
}
