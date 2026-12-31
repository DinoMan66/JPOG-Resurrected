// AAirSteer: steering of flying units.
#include "AAirSteer.h"
#include "TMath.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAirSteer)

void AAirSteer::SetDesiredSpeed(float)
{
}

float AAirSteer::GetSpeedFromModifier(float)
{
    return GetSpeed();
}

bool AAirSteer::SetSeekOffset(float)
{
    return false;
}

float AAirSteer::GetAngularVelocity()
{
    return 0.0f;
}

float AAirSteer::GetSpeedRatio()
{
    return 0.0f;
}

bool AAirSteer::SeekConstant()
{
    return false;
}

const ASteerTraits& AAirSteer::GetTraits()
{
    return m_oTraits;
}

void AAirSteer::SetSpeed(float)
{
}

float AAirSteer::GetSpeed()
{
    return m_oVelocity.Magnitude();
}

void AAirSteer::GetMovementDir(Toshi::TVector3& direction)
{
    direction = m_oMovementDir;
}

void AAirSteer::GetVelocity(Toshi::TVector3& velocity)
{
    velocity = m_oVelocity;
}

void AAirSteer::SetFacingDir(Toshi::TVector3& direction)
{
    m_oFacing = direction;
}

void AAirSteer::SetPosition(Toshi::TVector3& position)
{
    m_oPosition = position;
}

void AAirSteer::GetFacingDir(Toshi::TVector3& direction)
{
    direction = m_oFacing;
}

void AAirSteer::GetPosition(Toshi::TVector3& position)
{
    position = m_oPosition;
}

Toshi::TVector3 AAirSteer::GetMovementDir()
{
    return m_oMovementDir;
}

Toshi::TVector3 AAirSteer::GetVelocity()
{
    return m_oVelocity;
}

Toshi::TVector3 AAirSteer::GetFacingDir()
{
    return m_oFacing;
}

Toshi::TVector3 AAirSteer::GetPosition()
{
    return m_oPosition;
}

float AAirSteer::GetMaxSpeed()
{
    float speedModifier = m_fSpeedModifier;
    return speedModifier * GetTraits().m_unk20;
}

void AAirSteer::RemoveArrival()
{
    m_fUnk25C = -1.0f;
    m_fUnk260 = 0.0f;
    m_bHandleArrival = false;
    m_bArrivalComplete = false;
}

void AAirSteer::ApplyForce(const Toshi::TVector3& force)
{
    m_oForce.Add(force);
}

float AAirSteer::Imp_GetCollisionRadius()
{
    return m_oTraits.m_unk04;
}

void AAirSteer::Imp_StopSteeringEffect()
{
}

void AAirSteer::Imp_StartSteeringEffect()
{
}

int AAirSteer::Imp_GetMaxLOD() const
{
    return 0;
}

void AAirSteer::Imp_ChangedLOD(int)
{
}

void AAirSteer::Imp_Draw()
{
}

bool AAirSteer::Imp_Command_SeekDrive(unsigned char)
{
    return false;
}

bool AAirSteer::Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool)
{
    return false;
}

bool AAirSteer::Imp_Command_MaintainDistance(AUnit&, float)
{
    return false;
}

bool AAirSteer::Imp_Command_SetAvoidUnit(AUnit&, float, bool)
{
    return false;
}

bool AAirSteer::Imp_Command_None()
{
    return false;
}

bool AAirSteer::Imp_Command_StandStill()
{
    return false;
}

bool AAirSteer::Imp_Command_SeekRandomly()
{
    return false;
}

bool AAirSteer::Imp_Command_WanderLines()
{
    return false;
}

bool AAirSteer::Imp_Command_WanderPathfindingSpecific()
{
    return false;
}

bool AAirSteer::Imp_Command_FaceDirection(const Toshi::TVector3&)
{
    return false;
}

bool AAirSteer::Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool)
{
    return false;
}

bool AAirSteer::Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*)
{
    return false;
}

bool AAirSteer::Imp_SetSpeedModifier(float)
{
    return true;
}

bool AAirSteer::Imp_Update(float)
{
    m_bUnk251 = false;
    return true;
}

void AAirSteer::Imp_SetFacing(const Toshi::TVector3& facing)
{
    m_oFacing = facing;
}

bool AAirSteer::Imp_SetPosition(const Toshi::TVector3& position)
{
    m_oPosition = position;
    return true;
}

void AAirSteer::Imp_ClearTarget()
{
}

bool AAirSteer::Imp_Create(ASteer&, int)
{
    return false;
}

void AAirSteer::AttachRotationArrival(const Toshi::TVector3& direction, float time)
{
    m_oRotationArrivalDir = Toshi::TVector2(direction.x, direction.z);
    m_bRotationArrival = true;
    // never less than a millisecond
    m_fRotationArrivalTime = (time < 0.001f) ? 0.001f : time;
}

Toshi::TVector3 AAirSteer::GetRelativeToWorld(const Toshi::TVector3& offset) const
{
    Toshi::TVector3 forward = m_oFacing;
    forward.Normalise();
    Toshi::TVector3 up = Toshi::TVector3::VEC_POSY;
    Toshi::TVector3 right = forward;
    right.CrossProduct(up, forward);
    right.Normalise();
    Toshi::TVector3 world = forward * offset.z + right * offset.x + up * offset.y;
    return world;
}

Toshi::TVector3 AAirSteer::GetRelativeToVehicle(const Toshi::TVector3& offset) const
{
    Toshi::TVector3 forward = m_oFacing;
    forward.Normalise();
    Toshi::TVector3 up = Toshi::TVector3::VEC_POSY;
    Toshi::TVector3 right = forward;
    right.CrossProduct(up, forward);
    right.Normalise();
    Toshi::TVector3 relative = offset;
    relative.z = Toshi::TVector3::DotProduct(forward, offset);
    relative.x = Toshi::TVector3::DotProduct(right, offset);
    relative.y = Toshi::TVector3::DotProduct(up, offset);
    return relative;
}

// The forces of the frame change the velocities and are used up
void AAirSteer::UpdateVelocity(float deltaTime)
{
    Toshi::TVector3 acceleration = m_oForce;
    acceleration /= GetTraits().m_unk0C;
    m_oVelocity.Add(acceleration * deltaTime);
    m_oRotationalVelocity.Add(m_oRotationAccum * deltaTime);
    m_oRotationAccum = Toshi::TVector3::VEC_ZERO;
    m_oForce = Toshi::TVector3::VEC_ZERO;
}

// The drag against the velocity: half the density of the air (1.0) times the square of the speed, the coefficient and the area
Toshi::TVector3 AAirSteer::CalcAirResistance(const Toshi::TVector3& velocity, float area, float dragCoefficient)
{
    float speed = velocity.Magnitude();
    Toshi::TVector3 force(Toshi::TVector3::VEC_ZERO);
    if (speed <= Toshi::TMath::FLOATEPSILON)
    {
        force = Toshi::TVector3::VEC_ZERO;
    }
    else
    {
        force.Multiply(velocity, -(speed * speed * 1.0f * dragCoefficient / 2.0f) * area / speed);
    }
    return force;
}
