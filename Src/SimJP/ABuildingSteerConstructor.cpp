// ABuildingSteer: the constructor.
#define TVECTOR_IMPLICIT_COPY
#include "ABuildingSteer.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "ASteerInteractions.h"

ABuildingSteer::ABuildingSteer()
    : m_pKinematics(0), m_pBuilding(0), m_pExitRoadPoint(0), m_iState(0), m_oStartPosition(Toshi::TVector3::VEC_ZERO)
    , m_oStartDirection(Toshi::TVector3::VEC_ZERO)
{
}

ABuildingSteer::~ABuildingSteer()
{
    if (m_pSteerInteraction != 0)
    {
        m_pSteerInteraction->CancelInteraction(this);
        static_cast<AActiveUnit&>(GetParentUnit()).GetAnimatableObject()->SetAutoBlend(true);
    }
    if (m_iState == 4)
    {
        AUnitBuilding& building = *m_pBuilding;
        if ((building.GetUnitFlags() & AUnit::UNITFLAG_DYING) == 0 && m_oUserData.m_pCurrentPath != 0)
        {
            m_oUserData.m_pCurrentPath->RemoveUser(building, GetParentUnit(), m_oUserData);
        }
    }
    if (m_pKinematics != 0)
    {
        delete m_pKinematics;
    }
}
