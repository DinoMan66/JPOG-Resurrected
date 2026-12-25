// ANamedAnimation: the names of start and loop animations.
#include "AAnimatableObject.h"
#include "AAnimatableObjectType.h"

ANamedAnimation::ANamedAnimation()
{
    m_iState = 0x32;
}

bool ANamedAnimation::Initialise(const char* name)
{
    m_oName = name;
    m_iState = AAnimatableObjectType::FindState(m_oName);
    return m_iState != 0x32;
}

// The name of a start animation ends in _st
bool ANamedAnimation::IsStartAnimation() const
{
    int length = m_oName.Length();
    if (length > 3)
    {
        return m_oName[length - 3] == '_' && m_oName[length - 2] == 's' && m_oName[length - 1] == 't';
    }
    return false;
}

Toshi::TCString ANamedAnimation::GetLoopNameFromStartName() const
{
    Toshi::TCString name;
    int index = m_oName.FindReverse('_', -1);
    if (index != -1)
    {
        name = static_cast<const char*>(m_oName);
        name.Truncate(index);
        name += "_lp";
    }
    else
    {
        name = "lp";
    }
    return name;
}

ANamedAnimation ANamedAnimation::GetLoopAnimFromStartName() const
{
    Toshi::TCString name = GetLoopNameFromStartName();
    ANamedAnimation animation;
    animation.m_iState = m_iState;
    animation.m_oName = name;
    return animation;
}

void ANamedAnimation::CopyFrom(const ANamedAnimation& other)
{
    m_oName = static_cast<const char*>(other.m_oName);
    m_iState = other.m_iState;
}
