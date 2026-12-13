// AWorldCamera: the park overview camera.
#include "AWorldCamera.h"
#include "AUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AWorldCamera)

bool AWorldCamera::OnCreate()
{
    return true;
}

float AWorldCamera::ConstMaxDistance() const
{
    return m_fMaxDistance;
}

bool AWorldCamera::ConstClipToWorld() const
{
    return g_bCameraClipToWorld;
}

float AWorldCamera::ConstMinPitch() const
{
    return m_fMinPitch;
}

float AWorldCamera::ConstDefaultDistance() const
{
    return m_fDefaultDistance;
}

float AWorldCamera::ConstDefaultPitch() const
{
    return ConstMaxPitch();
}

float AWorldCamera::ConstRotationAccelerationAngle() const
{
    return g_8b61e8;
}

float AWorldCamera::ConstRotationMaxVelocity() const
{
    return g_8b61ec;
}

float AWorldCamera::ConstTerrainOffset() const
{
    return m_fTerrainOffset;
}

int AWorldCamera::GetDirection()
{
    return m_iDirection;
}

int AWorldCamera::GetZoomLevel()
{
    return m_iZoomLevel;
}

void AWorldCamera::SetInterpFovDirect(bool interpolate)
{
    m_fInterpFov = static_cast<float>(interpolate);
}

void AWorldCamera::SetZoomLevel(int level)
{
    if (level >= 3)
    {
        m_iZoomLevel = 3;
    }
    else if (level >= 0)
    {
        m_iZoomLevel = level;
    }
    else
    {
        m_iZoomLevel = 0;
    }
    f528d30();
}

void AWorldCamera::InputZoomOut()
{
    int level = m_iZoomLevel + 1;
    if (level >= 3)
    {
        m_iZoomLevel = 2;
    }
    else
    {
        m_iZoomLevel = level;
    }
    f528d30();
}

void AWorldCamera::InputZoomIn()
{
    int level = m_iZoomLevel - 1;
    if (level < 0)
    {
        m_iZoomLevel = 0;
    }
    else
    {
        m_iZoomLevel = level;
    }
    f528d30();
}

void AWorldCamera::InputZoomIn(float amount)
{
    InputZoomOut(-amount);
}

void AWorldCamera::InputRotateDown()
{
}

void AWorldCamera::InputRotateUp()
{
}

void AWorldCamera::InputRotateRight()
{
    int direction = m_iDirection + 1;
    if (direction >= 4)
    {
        m_iDirection = 0;
    }
    else
    {
        m_iDirection = direction;
    }
    f528ce0(1);
}

void AWorldCamera::InputRotateLeft()
{
    int direction = m_iDirection - 1;
    if (direction >= 0)
    {
        m_iDirection = direction;
    }
    else
    {
        m_iDirection = 3;
    }
    f528ce0(0);
}

void AWorldCamera::InputRotateDown(float amount)
{
    if (amount != 0.0f)
    {
        m_fRotateSpeed = -amount * 2.0f;
    }
}

void AWorldCamera::InputRotateUp(float amount)
{
    if (amount != 0.0f)
    {
        m_fRotateSpeed = amount * 2.0f;
    }
}

void AWorldCamera::InputPushDown(float amount)
{
}

float AWorldCamera::ConstMinAltitude() const
{
    return -9.0f;
}

float AWorldCamera::ConstMaxAltitude() const
{
    return -82.0f;
}

bool __stdcall AWorldCamera::CanCollideWithCamera(AUnit* unit)
{
    if (unit)
    {
        if (unit->GetUnitFlags() & 0x2000)
        {
            return true;
        }
        return false;
    }
    return false;
}
