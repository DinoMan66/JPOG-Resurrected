// ASafariSteer: construction and destruction.
#define TVECTOR_IMPLICIT_COPY
#include "ASafariSteer.h"
#include "TNewDelete.h"

extern float g_8c50f0;                     // the fuel that the jeep can hold
extern float g_8c50f4;

ASafariSteer::ASafariSteer()
    : m_oPosition(Toshi::TVector3::VEC_ZERO),
      m_oFacing(Toshi::TVector3::VEC_POSX),
      m_fCGrad(0.0f),
      m_fTraction(1.0f),
      m_fRPMs(0.0f),
      m_fGarageDoorWaitTime(0.0f),
      m_vSourceWaypoint(Toshi::TVector2::VEC_ZERO),
      m_vDestWaypoint(Toshi::TVector2::VEC_ZERO),
      m_vSteeringFacing(Toshi::TVector3::VEC_POSX),
      m_oUnk74(m_vSteeringFacing),
      m_fSpeed(0.0f),
      m_bSteeringEffect(false),
      m_bAtDesiredPosition(true),
      m_pNetwork(0),
      m_pPreviousPoint(0),
      m_bRideComplete(false),
      m_iSteerState(3),
      m_iAvoidState(4),
      m_uiFlags(0),
      m_iPointIndex(0),
      m_fFuel(180.0f),
      m_fMaxFuel(180.0f),
      m_unkE8(0),
      m_unkE9(0),
      m_oUnkF0(Toshi::TVector2::VEC_ZERO),
      m_unkF8(0),
      m_unkFC(0),
      m_unk100(0),
      m_bDepotDoorOpen(false),
      m_unk324(-1),
      m_unk328(0.0f),
      m_unk32C(0.0f),
      m_unk330(0),
      m_unk331(0),
      m_unk334(0.0f)
{
    m_fLastAngSpeed = 0.0f;
    m_fAngularVelocity = 0.0f;
    m_uiFlags |= 3;
    m_fMaxFuel = g_8c50f0;
    m_unkEC = g_8c50f4;
}

ASafariSteer::~ASafariSteer()
{
}
