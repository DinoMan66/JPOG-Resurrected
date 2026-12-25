// AVisRideComponent: construction.
#include "AVisRideComponent.h"
#include "TNewDelete.h"

AVisRideComponent::AVisRideComponent()
    : m_unk24(1)
    , m_fRideActiveTime(0.0f)
    , m_fCommenceRideWait(0.0f)
    , m_fLastArrival(0.0f)
    , m_aoVisitorsInRide(10)
    , m_aoStrandedVisitors(10)
    , m_aoRescuedUnits(10)
    , m_iMaxOnRide(3)
    , m_iMaxQueued(5)
    , m_eBuildingStatus(1)
    , m_iNumQueued(0)
    , m_iRideState(0)
    , m_bExitLocked(false)
    , m_bEntryLocked(true)
    , m_unk7C(0.0f)
    , m_bClosed(false)
    , m_bExitFromQueue(false)
    , m_bStartWithoutVisitors(false)
{
}
