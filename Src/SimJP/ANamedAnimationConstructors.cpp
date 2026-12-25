// ANamedAnimation: construction.
#include "AAnimatableObject.h"

ANamedAnimation::ANamedAnimation(const ANamedAnimation& other)
{
    CopyFrom(other);
}

ANamedAnimation::ANamedAnimation(const char* name)
{
    Initialise(name);
}
