// AAttachedTransform
#include <stddef.h>
#include "AAnimatableObject.h"
#include "TTransformObject.h"
#include "TNewDelete.h"

bool AAttachedTransform::TransformExists() const
{
    return m_pTransform != NULL;
}

AAttachedTransform& AAttachedTransform::operator=(const AAttachedTransform& other)
{
    Assign(other.m_pTransform);
    return *this;
}

void AAttachedTransform::Assign(const Toshi::TTransformObject* transform)
{
    if (m_pTransform != transform)
    {
        RemoveTransform();
        if (transform == 0)
        {
            m_pTransform = 0;
            return;
        }
        m_pTransform = new Toshi::TTransformObject(*transform);
    }
}

