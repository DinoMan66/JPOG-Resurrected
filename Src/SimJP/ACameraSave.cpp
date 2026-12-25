// Camera: saving.
#include "ACameraMove.h"
#include "ASaveData.h"

bool ACameraMove::Camera::Serialise(ASaveData& data)
{
    data.PutValue("Pos", m_oPosition);
    data.PutValue("Rot", m_oFacing);
    data.PutValue("Fov", m_fFieldOfView);
    return true;
}
