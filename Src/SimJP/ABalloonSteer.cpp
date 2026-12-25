// ABalloonSteer: the steering of the park balloon.
#include "ABalloonSteer.h"
#include "TMath.h"
#include "AActiveUnit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ABalloonSteer)


float ABalloonSteer::GetRadius() const
{
    return 10.0f;
}

float ABalloonSteer::GetMaxHeight() const
{
    return -20.0f;
}

float ABalloonSteer::GetMinHeight() const
{
    return 0.0f;
}

bool ABalloonSteer::Imp_HasArrived() const
{
    return m_bArrived;
}

bool ABalloonSteer::Imp_Command_StandStill()
{
    Command_Hover();
    return true;
}

bool ABalloonSteer::Imp_Update(float deltaTime)
{
    bool arrived = false;
    Toshi::TMath::Clip(deltaTime, 0.0f, 0.1f);
    static_cast<AActiveUnit*>(m_pUnitProxy->GetUnit())->SetHashing(m_eState == 5 ? false : true);
    switch (m_eState)
    {
    case 5:
        arrived = true;
        break;
    case 8:
        arrived = DoState_Takeoff(deltaTime);
        break;
    case 9:
        arrived = DoState_Flying(deltaTime);
        break;
    case 4:
        arrived = DoState_Landing(deltaTime);
        break;
    case 2:
        break;
    }
    if (arrived)
    {
        m_bArrived = true;
    }
    UpdateForces(deltaTime);
    return AAirSteer::Imp_Update(deltaTime);
}

bool ABalloonSteer::Imp_SetPosition(const Toshi::TVector3& position)
{
    m_oPosition = position;
    m_oPoint2 = position;
    m_oPoint1 = position;
    return true;
}
