// ACameraMove: the transitions that blend from one transition to the next.
#include "ACameraMove.h"
#include "TNewDelete.h"

namespace ACameraMove
{

BlendTransition::BlendTransition(Transition* from, Transition* to, float start, float length)
    : m_pFrom(from), m_pTo(to), m_fStart(start), m_fLength(length)
{
}

BlendTransition::~BlendTransition()
{
    delete m_pFrom;
    delete m_pTo;
}

void BlendTransition::Set(Transition* from, Transition* to, float start, float length)
{
    delete m_pFrom;
    delete m_pTo;
    m_pFrom = from;
    m_pTo = to;
    m_fStart = start;
    m_fLength = length;
}

BlendInOutTransition::BlendInOutTransition()
    : m_pFirst(0), m_pSecond(0), m_pThird(0), m_fLength(0.0f)
{
}

BlendInOutTransition::BlendInOutTransition(Transition* first, Transition* second, Transition* third, float length)
    : m_pFirst(first), m_pSecond(second), m_pThird(third), m_fLength(length)
{
}

BlendInOutTransition::~BlendInOutTransition()
{
    delete m_pFirst;
    delete m_pSecond;
    delete m_pThird;
}

void BlendInOutTransition::Blend(Camera& camera, Transition* from, float fromTime, Transition* to, float toTime, float fraction)
{
    Camera fromFrame;
    Camera toFrame;
    from->GetFrameData(fromTime, fromFrame);
    to->GetFrameData(toTime, toFrame);
    camera.Interpolate(fromFrame, toFrame, fraction);
}

} // namespace ACameraMove
