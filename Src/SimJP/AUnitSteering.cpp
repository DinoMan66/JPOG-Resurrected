// AUnit: replacing the steering.
#include "AUnit.h"
#include "ASteer.h"
#include "TObject.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "ASelectState.h"

bool AUnit::SwitchSteeringClass(const Toshi::TClass& steerClass)
{
    m_pSteer->CancelSteerInteraction();
    ASteer* steer = static_cast<ASteer*>(steerClass.CreateObject());
    if (steer->Create(*m_pSteer, GetSimLOD()) == true)
    {
        delete m_pSteer;
        m_pSteer = steer;
        return true;
    }
    return false;
}

ARootState* AUnit::CreateJumpToUnitState()
{
    return new ASelectState(m_oProxy);
}
