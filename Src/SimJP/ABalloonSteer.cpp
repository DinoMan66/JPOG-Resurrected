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
    bool hashing = true;
    if (m_eState == 5)
    {
        hashing = false;
    }
    static_cast<AActiveUnit*>(m_pUnitProxy->GetUnit())->SetHashing(hashing);
    if (m_eState != 2)
    {
        if (m_eState == 4)
        {
            arrived = DoState_Landing(deltaTime);
        }
        else if (m_eState == 9)
        {
            arrived = DoState_Flying(deltaTime);
        }
        else if (m_eState == 8)
        {
            arrived = DoState_Takeoff(deltaTime);
        }
        else if (m_eState == 5)
        {
            arrived = true;
        }
    }
    if (arrived)
    {
        m_bArrived = true;
    }
    AHelicopterSteer::UpdateForces(deltaTime);
    return AAirSteer::Imp_Update(deltaTime);
}

bool ABalloonSteer::Imp_SetPosition(const Toshi::TVector3& position)
{
    m_oPoint1 = m_oPoint2 = m_oPosition = position;
    return true;
}
