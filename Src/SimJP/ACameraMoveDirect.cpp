// ACameraMove: the transitions that hold cameras.
#include "ACameraMove.h"
#include "TNewDelete.h"

namespace ACameraMove
{

DirectTransition::DirectTransition(const Camera& start, const Camera& end, float length)
    : m_oStartFrame(start), m_oEndFrame(end), m_fLength(length)
{
}

DirectTransition::~DirectTransition()
{
}

void DirectTransition::Set(const Camera& start, const Camera& end, float length)
{
    m_oStartFrame.SetFrom(start);
    m_oEndFrame.SetFrom(end);
    m_fLength = length;
}

StaticCameraTransition::~StaticCameraTransition()
{
}

DynamicCameraTransition::~DynamicCameraTransition()
{
}

void DynamicCameraTransition::GetStartFrame(Camera& camera)
{
    Update();
    camera.SetFrom(m_oCamera);
}

void DynamicCameraTransition::GetEndFrame(Camera& camera)
{
    Update();
    camera.SetFrom(m_oCamera);
}

void DynamicCameraTransition::GetFrameData(float time, Camera& camera)
{
    Update();
    camera.SetFrom(m_oCamera);
}

} // namespace ACameraMove
