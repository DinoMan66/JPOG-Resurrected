// AHelicopterSteer: running the current state.
#include "AHelicopterSteer.h"

extern float g_8c51b4;      // how long the rotor takes to reach its speed
void AHelicopterSteer::ExecCurrState(float deltaTime)
{
    bool done = false;
    if (m_eState != 0)
    {
        m_fElevateControl = 0.0f;
        m_oTranslateControl = Toshi::TVector2::VEC_ZERO;
        m_fRotateControl = 0.0f;
    }
    switch (m_eState)
    {
    case 0:
        done = DoState_UserControl(deltaTime);
        break;
    case 1:
    case 2:
        done = true;
        break;
    case 3:
        StopMovement();
        break;
    case 4:
        done = DoState_Landing(deltaTime);
        break;
    case 5:
        done = DoState_Landed(deltaTime);
        break;
    case 6:
        done = DoState_PreTakeoff(deltaTime);
        break;
    case 7:
        done = DoState_Flying(deltaTime);
        if (done)
        {
            m_bTakingOff = false;
        }
        break;
    case 8:
        done = DoState_Takeoff(deltaTime);
        break;
    case 9:
    case 10:
        done = DoState_Flying(deltaTime);
        break;
    case 11:
        done = DoState_FlyingToTarget_Strafe(deltaTime);
        break;
    default:
        done = false;
        break;
    }
    if (done)
    {
        SetNextState();
    }
    if (m_eState == 2 || m_eState == 5)
    {
        m_bArrived = true;
    }
}

bool AHelicopterSteer::DoState_PreTakeoff(float deltaTime)
{
    if (m_fAestheticRotorSpeed < 1.0f)
    {
        m_fAestheticRotorSpeed += deltaTime / g_8c51b4;
        if (m_fAestheticRotorSpeed > 1.0f)
        {
            m_fAestheticRotorSpeed = 1.0f;
        }
    }
    if (m_fAestheticRotorSpeed >= 1.0f)
    {
        m_fAestheticRotorSpeed = 1.0f;
        m_bOnGround = false;
        SetState_Takeoff();
    }
    return false;
}
