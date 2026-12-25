// APrimSphere: a sphere used for collision.
#include "APrimSphere.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APrimSphere)

APrimSphere::APrimSphere()
    : APrim(PRIMTYPE_SPHERE),
      m_fRadius(0.0f)
{
}

APrimSphere::APrimSphere(float radius)
    : APrim(PRIMTYPE_SPHERE),
      m_fRadius(radius)
{
}

void APrimSphere::Set(float radius)
{
    m_fRadius = radius;
}

APrimSphere::APrimSphere(const APrimSphere& other)
    : APrim(other),
      m_fRadius(other.m_fRadius)
{
}
