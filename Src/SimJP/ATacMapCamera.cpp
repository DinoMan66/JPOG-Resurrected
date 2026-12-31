// ATacMapCamera: the camera of the tactical map.
#include "ATacMapCamera.h"
#include "TNewDelete.h"
#include "TMath.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ATacMapCamera)

void ATacMapCamera::BackupVariables()
{
}

bool ATacMapCamera::OnCreate()
{
    return true;
}

void ATacMapCamera::InputZoomOut()
{
}

void ATacMapCamera::InputZoomIn()
{
}

void ATacMapCamera::InputRotateDown()
{
}

void ATacMapCamera::InputRotateUp()
{
}

void ATacMapCamera::InputRotateRight()
{
}

void ATacMapCamera::InputRotateLeft()
{
}

void ATacMapCamera::InputPushDown(float amount)
{
}

float ATacMapCamera::ConstMaxDistance() const
{
    return m_fMaxDistance;
}

float ATacMapCamera::ConstDefaultPitch() const
{
    return ConstMaxPitch();
}

void ATacMapCamera::ZoomOutTo(float zoom)
{
    m_fZoomTarget = zoom;
    m_bZoomingOut = true;
}

void ATacMapCamera::SetZoomLevel(int level)
{
}

int ATacMapCamera::GetZoomLevel()
{
    return 0;
}

void ATacMapCamera::ResetVariables()
{
}

bool ATacMapCamera::IsPitchAtMax()
{
    return false;
}

void ATacMapCamera::SettMaxDistance(float distance)
{
    m_fMaxDistance = distance;
}

void ATacMapCamera::Reset()
{
    m_unk3E4 = false;
}

int ATacMapCamera::GetDirection()
{
    return m_iDirection;
}

void ATacMapCamera::SetUpdateModifier(float modifier)
{
    m_fUpdateModifier = modifier;
}

void ATacMapCamera::InputRotateDown(float amount)
{
    if (amount != 0.0f)
    {
        RotateVPUp(-amount * scm_fRotateSpeed);
    }
}

void ATacMapCamera::InputRotateUp(float amount)
{
    if (amount != 0.0f)
    {
        RotateVPUp(amount * scm_fRotateSpeed);
    }
}

void ATacMapCamera::InputRotateRight(float amount)
{
    if (amount != 0.0f)
    {
        RotateVPRight(amount * scm_fRotateSpeed);
    }
}

void ATacMapCamera::InputRotateLeft(float amount)
{
    if (amount != 0.0f)
    {
        RotateVPRight(-amount * scm_fRotateSpeed);
    }
}

ATacMapCamera::~ATacMapCamera()
{
}

bool ATacMapCamera::HasFinished()
{
    if (GetFlag(static_cast<FLAGS>(0)))
    {
        return m_unk3E4;
    }
    if (GetFlag(static_cast<FLAGS>(1)))
    {
        return m_unk3E4;
    }
    m_unk3E4 = true;
    m_bZoomingOut = false;
    return m_unk3E4;
}

ATacMapCamera::ATacMapCamera()
{
    m_fMaxDistance = AWorldCamera::m_fMaxDistance;
    m_unk3DC = false;
    m_fUpdateModifier = 1.0f;
    SetPitch(-Toshi::TMath::PI * 0.5f, true);
    SetDistance(ATacMapCamera::ConstMaxDistance() * 0.6f, true);
    SetFlag(static_cast<FLAGS>(6), false);
    SetFlag(static_cast<FLAGS>(8), false);
}
