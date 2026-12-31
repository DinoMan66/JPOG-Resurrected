// ARoadIntersection
#include "ARoadPoint.h"

ARoadIntersection::~ARoadIntersection()
{
}

const AVisitorTemptation& ARoadIntersection::GetTemptation() const
{
    return *this;
}

AUnitBuilding* ARoadIntersection::GetBuilding(int index)
{
    return static_cast<AUnitBuilding*>(m_aBuildings[index] == 0 ? 0 : m_aBuildings[index]->GetUnit());
}

// The float is not used.
bool ARoadIntersection::AddEffect(const AVisitorTemptation& temptation, float unused)
{
    return AVisitorTemptation::AddEffect(temptation, 0, false);
}

// ARoadPoint's intersection queries (in the original they sit next to ARoadIntersection's own).
AKinematicsObstructionArray* ARoadPoint::GetKinematicsObstructionArray() const
{
    if (m_pIntersection == 0)
    {
        return 0;
    }
    return m_pIntersection->GetKinematicsObstructionArray();
}

void ARoadPoint::GetDecisionTemptations(AVisitorTemptationRef* const left, int& numLeft, AVisitorTemptationRef* const right, int& numRight) const
{
    if (m_pIntersection)
    {
        m_pIntersection->GetDecisionTemptations(*this, left, numLeft, right, numRight);
        return;
    }
    numLeft = 0;
    numRight = 0;
}
