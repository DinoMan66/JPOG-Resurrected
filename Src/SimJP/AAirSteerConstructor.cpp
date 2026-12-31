// AAirSteer: the constructor.
#define TVECTOR_IMPLICIT_COPY
#include "AAirSteer.h"
#include "AActiveUnit.h"

AAirSteer::AAirSteer()
    : m_oForce(Toshi::TVector3::VEC_ZERO), m_oRotationAccum(Toshi::TVector3::VEC_ZERO), m_oRotationalVelocity(Toshi::TVector3::VEC_ZERO),
      m_oPosition(Toshi::TVector3::VEC_ZERO), m_oFacing(Toshi::TVector3::VEC_POSX), m_oVelocity(Toshi::TVector3::VEC_ZERO),
      m_oMovementDir(Toshi::TVector3::VEC_ZERO), m_oActualTranslateControl(Toshi::TVector2::VEC_ZERO), m_fMaxForceForwards(0.0f),
      m_fMaxForceRight(0.0f), m_fMaxForceUp(0.0f), m_fMaxForceDown(0.0f), m_fMaxAccelPosRot(0.0f), m_fMaxAccelNegRot(0.0f),
      m_fRotationalDamping(0.0f), m_fElevateArrivalUp(0.0f), m_fElevateArrivalDown(0.0f), m_fMaxSpeedUp(0.0f), m_fMaxSpeedDown(0.0f),
      m_fCrossSectionalArea_Side(0.0f), m_fCrossSectionalArea_Front(0.0f), m_fCrossSectionalArea_Top(0.0f), m_fDragCoeff_Side(0.0f),
      m_fDragCoeff_Front(0.0f), m_fDragCoeff_Top(0.0f), m_iNumAvoidedUnits(0), m_fHashRadius(30.0f), m_bHandleArrival(false),
      m_oArrivalTarget(Toshi::TVector3::VEC_ZERO), m_fArrivalDist(0.0f), m_bArrivalComplete(false), m_bRotationArrival(false),
      m_oRotationArrivalDir(Toshi::TVector2::VEC_ZERO), m_fRotationArrivalTime(0.0f), m_bHardCollisions(false), m_bUnk251(false),
      m_unk254(1.0f), m_pParentClass(0), m_fUnk25C(-1.0f), m_fUnk260(0.0f)
{
    m_pParentClass = Toshi::TClass::Find("AUnitTornado", &AActiveUnit::m_sClass);
}
