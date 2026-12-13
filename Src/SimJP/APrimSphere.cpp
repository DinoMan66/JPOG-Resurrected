// APrimSphere: a sphere used for collision.
#include "APrimSphere.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APrimSphere)

float APrimSphere::GetRadius() const
{
    return m_fRadius;
}

void APrimSphere::Set(float radius)
{
    m_fRadius = radius;
}
