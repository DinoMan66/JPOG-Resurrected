// ACameraMove::Camera: taking over the position and the facing of something else.
#include "ACameraMove.h"
#include "ACamera.h"

namespace ACameraMove
{

void Camera::SetFrom(const ACamera& camera)
{
    m_oPosition = camera.GetPosition();
    m_oFacing = camera.GetOrientation();
    m_fFieldOfView = camera.GetFieldOfView();
}

void Camera::SetFrom(const Toshi::TMatrix44& transform)
{
    transform.GetTranslate(m_oPosition);
    Toshi::TMatrix44::MatToQuat(m_oFacing, transform);
}

} // namespace ACameraMove
