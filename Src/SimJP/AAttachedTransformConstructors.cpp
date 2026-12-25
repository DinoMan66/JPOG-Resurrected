// AAttachedTransform: construction, destruction and access (Transform calls TransformExists out of line).
#include "AAnimatableObject.h"
#include "TNewDelete.h"
#include "TTransformObject.h"

AAttachedTransform::AAttachedTransform()
    : m_pTransform(0)
{
}

AAttachedTransform::AAttachedTransform(const AAttachedTransform& other)
{
    Assign(other.m_pTransform);
}

AAttachedTransform::~AAttachedTransform()
{
    delete m_pTransform;
}

Toshi::TTransformObject& AAttachedTransform::Transform()
{
    if (!TransformExists())
    {
        m_pTransform = new Toshi::TTransformObject();
    }
    return *m_pTransform;
}
