// ABuildingSteer: the constructor.
#define TVECTOR_IMPLICIT_COPY
#include "ABuildingSteer.h"
#include "ASteerInteractions.h"

ABuildingSteer::ABuildingSteer()
    : m_pKinematics(0), m_pBuilding(0), m_pExitRoadPoint(0), m_iState(0), m_oStartPosition(Toshi::TVector3::VEC_ZERO)
    , m_oStartDirection(Toshi::TVector3::VEC_ZERO)
{
}
