// ABalloonSteer (SimJP.exe): the constructor.
#include "ABalloonSteer.h"

ABalloonSteer::ABalloonSteer()
    : m_bArrived(false), m_fSwayModifier(0.0f), m_fArrivalDist(0.0f)
{
    m_eState = static_cast<State>(2);
    m_fFlightHeight = 24.0f;
}
