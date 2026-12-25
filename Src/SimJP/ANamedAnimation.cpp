// ANamedAnimation
#include "AAnimatableObject.h"

bool ANamedAnimation::IsStateValid() const
{
    return m_iState != 0x32;
}

ANamedAnimation& ANamedAnimation::operator=(const ANamedAnimation& other)
{
    CopyFrom(other);
    return *this;
}
