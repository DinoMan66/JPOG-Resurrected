// AFollowCamera: the camera that follows a unit.
#include "AFollowCamera.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "TMath.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFollowCamera)

float AFollowCamera::GetVertMaxLockAngle()
{
    return m_fVertLockAngle;
}

float AFollowCamera::GetVertMinLockAngle()
{
    return m_fVertLockAngle;
}

void AFollowCamera::SetForwardsOffsetHack(float offset)
{
    m_fForwardsOffset = offset;
}

void AFollowCamera::InputPushDown(float amount)
{
}

float AFollowCamera::ConstDefaultPitch() const
{
    return m_fDefaultPitch;
}

void AFollowCamera::UnlockVertAngle()
{
    m_bVertAngleLocked = false;
}

void AFollowCamera::RotationLockAsOffset(bool lock)
{
    m_bRotationLockAsOffset = lock;
    m_fRotationOffset = 0.0f;
}

float AFollowCamera::ConstMaxPitch() const
{
    if (m_bVertAngleLocked)
        return 0.0f;
    return m_fDefaultPitch;
}

AFollowCamera::~AFollowCamera()
{
}

extern float g_8c50c4;

float AFollowCamera::ConstMaxDistance() const
{
    return ConstMinDistance() + g_8c50c4;
}

void AFollowCamera::InputZoomIn(float amount)
{
    InputZoomOut(-amount);
}

// When the rotation is locked as an offset, turning the camera also moves the offset
void AFollowCamera::InputRotateRight(float amount)
{
    if (m_bRotationLockAsOffset)
        m_fRotationOffset += amount;
    AWorldCamera::InputRotateRight(amount);
}

// Pushing sideways turns the follow camera instead (it passes the push on as a rotation)
void AFollowCamera::InputPushLeft(float amount)
{
    if (m_bRotationLockAsOffset)
        m_fRotationOffset += amount;
    AWorldCamera::InputRotateLeft(amount);
}

void AFollowCamera::InputRotateLeft(float amount)
{
    InputRotateRight(-amount);
}

void AFollowCamera::InputPushRight(float amount)
{
    InputPushLeft(-amount);
}

void AFollowCamera::InputPushForwards(float amount)
{
    InputPushBackwards(-amount);
}

float AFollowCamera::GetDesiredDist() const
{
    return ConstMaxDistance();
}

void AFollowCamera::UnlockHorizAngle()
{
    m_bHorizAngleLocked = false;
    SetFlag((FLAGS)0x14, false);
}

// Keeps the point on the terrain
void AFollowCamera::ClipFocalPoint(Toshi::TVector3& point)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TMath::Clip(point.x, 0.0f, terrain->GetSizeX() - 1);
    Toshi::TMath::Clip(point.z, 0.0f, terrain->GetSizeZ() - 1);
}
