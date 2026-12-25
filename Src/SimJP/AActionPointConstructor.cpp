// AActionPoint: construction and copies.
#include "AActionPoint.h"
#include "TNewDelete.h"

AActionPoint::AActionPoint(float maxApproachAngle, const Toshi::TVector3& relativePos, const Toshi::TQuaternion& rotation)
    : m_uiValidActions(0), m_fMaxApproachAngle(maxApproachAngle), m_oRelativePos(relativePos), m_oRotation(rotation)
{
}

AActionPoint::AActionPoint(const AActionPoint& other)
{
    *this = other;
}

AActionPoint::~AActionPoint()
{
}

AActionPoint& AActionPoint::operator=(const AActionPoint& other)
{
    m_uiValidActions = other.m_uiValidActions;
    m_fMaxApproachAngle = other.m_fMaxApproachAngle;
    m_oRelativePos = other.m_oRelativePos;
    m_oRotation = other.m_oRotation;
    return *this;
}
