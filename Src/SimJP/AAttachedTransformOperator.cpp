// AAttachedTransform: the conversion to its transform (calls Transform out of line).
#define ATTACHEDTRANSFORM_TRANSFORM_NOT_INLINED
#include "AAnimatableObject.h"

AAttachedTransform::operator Toshi::TTransformObject&()
{
    return Transform();
}
