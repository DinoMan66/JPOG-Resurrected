// AFreeCamera: the freely flying camera.
#include "AFreeCamera.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFreeCamera)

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
    f50b720(facing);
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
    f50c580(-amount * 2.0f);
}

void AFreeCamera::InputRotateUp(float amount)
{
    f50c580(amount * 2.0f);
}

void AFreeCamera::InputRotateRight(float amount)
{
    f50c5b0(amount * 2.0f);
}

void AFreeCamera::InputRotateLeft(float amount)
{
    f50c5b0(-amount * 2.0f);
}

void AFreeCamera::InputPushLeft(float amount)
{
    f50bf00(-amount * 100.0f);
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
