// AFreeCamera: the freely flying camera.
#include "AFreeCamera.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFreeCamera)

AFreeCamera::AFreeCamera()
{
    SetDefaultValues();
    SetFlag(static_cast<FLAGS>(6), false);
    SetFlag(static_cast<FLAGS>(7), false);
    SetFlag(static_cast<FLAGS>(0xc), false);
    SetFlag(static_cast<FLAGS>(0xd), false);
    SetFlag(static_cast<FLAGS>(0x15), false);
    m_bLockHeight = false;
}

void AFreeCamera::SetLockHeight(bool lock)
{
    m_bLockHeight = lock;
}

bool AFreeCamera::OnCreate()
{
    return true;
}

float AFreeCamera::ConstMaxPitch() const
{
    return g_8b654c;
}

float AFreeCamera::ConstMinPitch() const
{
    return g_8b6548;
}

float AFreeCamera::ConstDefaultDistance() const
{
    return g_8b654c;
}

float AFreeCamera::ConstMinDistance() const
{
    return 0.0f;
}

float AFreeCamera::ConstMaxDistance() const
{
    return 1.1f;
}

const Toshi::TQuaternion& AFreeCamera::GetOrientation() const
{
    return m_oDesiredOrientation;
}

void AFreeCamera::InputZoomOut()
{
    InputZoomOut(1.0f);
}

void AFreeCamera::InputZoomIn()
{
    InputZoomIn(1.0f);
}

void AFreeCamera::InputRotateDown()
{
    InputRotateDown(1.0f);
}

void AFreeCamera::InputRotateUp()
{
    InputRotateUp(1.0f);
}

void AFreeCamera::InputRotateRight()
{
    InputRotateRight(1.0f);
}

void AFreeCamera::InputRotateLeft()
{
    InputRotateLeft(1.0f);
}

void AFreeCamera::InputPushDown(float amount)
{
}

void AFreeCamera::InputPushUp(float amount)
{
}

void AFreeCamera::SetFacing(const Toshi::TVector3& facing)
{
    ACamera::SetFacing(facing);
}

void AFreeCamera::InputZoomOut(float amount)
{
    InputRotateUp(amount);
}

void AFreeCamera::InputZoomIn(float amount)
{
    InputRotateDown(amount);
}

void AFreeCamera::InputRotateDown(float amount)
{
    RotateVPUp(-amount * 2.0f);
}

void AFreeCamera::InputRotateUp(float amount)
{
    RotateVPUp(amount * 2.0f);
}

void AFreeCamera::InputRotateRight(float amount)
{
    RotateVPRight(amount * 2.0f);
}

void AFreeCamera::InputRotateLeft(float amount)
{
    RotateVPRight(-amount * 2.0f);
}

void AFreeCamera::InputPushLeft(float amount)
{
    MoveRightHorizontal(-amount * 100.0f);
}

float AFreeCamera::ConstMinAltitude() const
{
    return -0.0f;
}

float AFreeCamera::ConstMaxAltitude() const
{
    return -82.0f;
}

AFreeCamera::~AFreeCamera()
{
}

void AFreeCamera::InputPushRight(float amount)
{
    MoveRightHorizontal(amount * AWorldCamera::scm_fMaxPushSpeed);
}

const ACamera& AFreeCamera::operator=(const ACamera& other)
{
    const ACamera& copy = AWorldCamera::operator=(other);
    SetFlag(static_cast<FLAGS>(2), false);
    SetFlag(static_cast<FLAGS>(6), false);
    SetFlag(static_cast<FLAGS>(1), false);
    SetFlag(static_cast<FLAGS>(0), false);
    SetFlag(static_cast<FLAGS>(7), false);
    SetFlag(static_cast<FLAGS>(0xC), false);
    SetFlag(static_cast<FLAGS>(0xD), false);
    SetFlag(static_cast<FLAGS>(0x15), false);
    return copy;
}

void AFreeCamera::InputPushForwards(float amount)
{
    if (m_bLockHeight == true)
    {
        MoveForwardsHorizontal(scm_fMaxPushSpeed * amount);
    }
    else
    {
        Toshi::TVector3 direction;
        Toshi::TQuaternion::RotateVector(direction, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
        Toshi::TVector3 focalPoint = GetFocalPoint();
        focalPoint.Add(direction * (scm_fMaxPushSpeed * amount));
        SetFocalPoint(focalPoint, false);
    }
}

void AFreeCamera::InputPushBackwards(float amount)
{
    float forwards = -amount;
    if (m_bLockHeight == true)
    {
        MoveForwardsHorizontal(scm_fMaxPushSpeed * forwards);
    }
    else
    {
        InputPushForwards(forwards);
    }
}
