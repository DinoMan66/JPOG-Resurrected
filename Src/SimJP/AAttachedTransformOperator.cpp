// AAttachedTransform: the conversion to its transform (calls Transform out of line).
#include "AAnimatableObject.h"

AAttachedTransform::operator Toshi::TTransformObject&()
{
    return Transform();
}
