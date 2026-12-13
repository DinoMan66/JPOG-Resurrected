// ABalloonSteer (SimJP.exe): take off and land.
#include "ABalloonSteer.h"

void ABalloonSteer::Command_Takeoff(const Toshi::TVector3& point)
{
    m_bArrived = false;
    f631230(point, 0.0f);
    f631d40();
}

void ABalloonSteer::Command_Land(const Toshi::TVector3& point)
{
    m_bArrived = false;
    f631230(point, 0.0f);
    f631ee0();
}
