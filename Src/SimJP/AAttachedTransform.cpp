// AAttachedTransform
#include <stddef.h>
#include "AAnimatableObject.h"
#include "TTransformObject.h"

bool AAttachedTransform::TransformExists() const
{
    return m_pTransform != NULL;
}

void AAttachedTransform::RemoveTransform()
{
    if (m_pTransform)
    {
        delete m_pTransform;
        m_pTransform = 0;
    }
}

AAttachedTransform& AAttachedTransform::operator=(const AAttachedTransform& other)
{
    Assign(other.m_pTransform);
    return *this;
}
