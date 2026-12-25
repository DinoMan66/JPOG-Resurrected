// ABalloonSteer (SimJP.exe): take off and land.
#include "ABalloonSteer.h"

void ABalloonSteer::Command_Takeoff(const Toshi::TVector3& point)
{
    m_bArrived = false;
    InitTargetData(point, 0.0f);
    SetState_Takeoff();
}

void ABalloonSteer::Command_Land(const Toshi::TVector3& point)
{
    m_bArrived = false;
    InitTargetData(point, 0.0f);
    SetState_Landing();
}
