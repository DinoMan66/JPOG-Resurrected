// APrimCapsule: a capsule collision primitive.
#include "APrimCapsule.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APrimCapsule)

APrimCapsule::APrimCapsule()
    : APrim(PRIMTYPE_CAPSULE),
      m_fRadius(0.0f),
      m_fLength(0.0f)
{
}

APrimCapsule::APrimCapsule(float length, float radius)
    : APrim(PRIMTYPE_CAPSULE),
      m_fRadius(radius),
      m_fLength(length)
{
}

float APrimCapsule::GetLengthDiv2() const
{
    return m_fLength / 2.0f;
}

float APrimCapsule::GetLength() const
{
    return m_fLength;
}

float APrimCapsule::GetRadius() const
{
    return m_fRadius;
}

void APrimCapsule::SetLength(float length)
{
    m_fLength = length;
}

void APrimCapsule::SetRadius(float radius)
{
    m_fRadius = radius;
}

void APrimCapsule::Set(float height, float radius)
{
    m_fLength = height;
    m_fRadius = radius;
}

APrimCapsule::APrimCapsule(const APrimCapsule& other)
    : APrim(other),
      m_fRadius(other.m_fRadius),
      m_fLength(other.m_fLength)
{
}
