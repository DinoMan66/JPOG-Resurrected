// ACamera: the point that it looks at and its direction.
#include "ACamera.h"
#include "TMath.h"

void ACamera::SetFocalPoint(const Toshi::TVector3& point, bool interpolate)
{
    SetFlag(static_cast<FLAGS>(0x10), true);
    if (interpolate)
    {
        m_oTargetPosition = point;
        m_oStartFocalPoint = m_oFocalPoint;
        m_fFocalPointProgress = 0.0f;
        SetFlag(static_cast<FLAGS>(0), true);
    }
    else if (!GetFlag(static_cast<FLAGS>(0)))
    {
        m_oTargetPosition = point;
        m_oFocalPoint = point;
    }
    else
    {
        m_oTargetPosition.Lerp(m_oTargetPosition, point, -m_fFocalPointProgress + 1.0f);
    }
}

void ACamera::SetFacing(const Toshi::TQuaternion& facing)
{
    SetFlag(static_cast<FLAGS>(0x10), true);
    m_oDesiredOrientation = facing;
    m_oPreviousOrientation = facing;
    m_oStartOrientation = facing;
    m_oTargetOrientation = facing;
    SetFlag(static_cast<FLAGS>(0xF), true);
}
