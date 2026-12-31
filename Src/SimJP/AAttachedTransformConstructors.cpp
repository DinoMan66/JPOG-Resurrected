// AAttachedTransform: construction and destruction.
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
