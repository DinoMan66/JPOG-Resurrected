// ACameraMove: the transitions that play another transition differently.
#include "ACameraMove.h"
#include "TMath.h"
#include "TNewDelete.h"

namespace ACameraMove
{

ReverseTransition::~ReverseTransition()
{
    delete m_pChild;
}

void ReverseTransition::Set(Transition* transition)
{
    delete m_pChild;
    m_pChild = transition;
    m_fLength = transition->GetLength();
}

void ReverseTransition::GetFrameData(float time, Camera& camera)
{
    m_pChild->GetFrameData(m_fLength - time, camera);
}

TimeScaleTransition::TimeScaleTransition()
    : m_pChild(0), m_fTimeScale(0.0f), m_fInverseTimeScale(0.0f)
{
}

TimeScaleTransition::~TimeScaleTransition()
{
    delete m_pChild;
}

void TimeScaleTransition::Set(Transition* transition, float timeScale)
{
    delete m_pChild;
    m_pChild = transition;
    SetTimeScale(timeScale);
}

void TimeScaleTransition::GetFrameData(float time, Camera& camera)
{
    if (m_fTimeScale >= Toshi::TMath::FLOATEPSILON)
    {
        m_pChild->GetFrameData(time * m_fInverseTimeScale, camera);
    }
    else
    {
        m_pChild->GetEndFrame(camera);
    }
}

} // namespace ACameraMove
