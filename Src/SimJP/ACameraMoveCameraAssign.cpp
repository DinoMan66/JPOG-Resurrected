// ACameraMove::Camera: assignment from a real camera.
#include "ACameraMove.h"
#include "ACamera.h"

namespace ACameraMove
{

void Camera::operator=(const ACamera& camera)
{
    SetFrom(camera);
}

} // namespace ACameraMove
