// ADebugCamera: the free camera of the debug build.
#include "ADebugCamera.h"
#include "TNewDelete.h"
#include "TMath.h"

extern float g_8b65c8;
extern float g_d0f87c;
extern float g_d0f880;
extern float g_d0f884;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADebugCamera)

bool ADebugCamera::OnCreate()
{
    return true;
}

float ADebugCamera::ConstTerrainOffset() const
{
    return -4.0f;
}

float ADebugCamera::ConstRotationMaxVelocity() const
{
    return g_d0f884;
}

float ADebugCamera::ConstRotationAccelerationAngle() const
{
    return g_8b65c8;
}

float ADebugCamera::ConstDefaultPitch() const
{
    return -Toshi::TMath::PI / 6.0f;
}

float ADebugCamera::ConstDefaultDistance() const
{
    return ConstMinDistance();
}

float ADebugCamera::ConstMaxPitch() const
{
    return -Toshi::TMath::PI * 0.1f;
}

float ADebugCamera::ConstMinPitch() const
{
    return -Toshi::TMath::PI * 0.5f + 0.2f;
}

bool ADebugCamera::ConstClipToWorld() const
{
    return false;
}

float ADebugCamera::ConstMinDistance() const
{
    return 50.0f;
}

void ADebugCamera::InputZoomOut(float amount)
{
    IncreaseDistance(amount * g_d0f880);
}

void ADebugCamera::InputZoomIn(float amount)
{
    IncreaseDistance(-amount * g_d0f880);
}

void ADebugCamera::InputRotateDown(float amount)
{
    RotateVPUp(-amount * g_d0f87c);
}

void ADebugCamera::InputRotateUp(float amount)
{
    RotateVPUp(amount * g_d0f87c);
}

void ADebugCamera::InputRotateRight(float amount)
{
    RotateVPRight(amount * g_d0f87c);
}

void ADebugCamera::InputRotateLeft(float amount)
{
    RotateVPRight(-amount * g_d0f87c);
}

float ADebugCamera::ConstMaxAltitude() const
{
    return -30.0f;
}

float ADebugCamera::ConstMinAltitude() const
{
    return -100.0f;
}

void ADebugCamera::SetCameraFlags()
{
    SetFlag(static_cast<FLAGS>(6), false);
}

ADebugCamera::ADebugCamera(const ADebugCamera& other)
    : ACamera(other)
{
}

ADebugCamera::~ADebugCamera()
{
}

float ADebugCamera::ConstMaxDistance() const
{
    return 300.0f;
}
