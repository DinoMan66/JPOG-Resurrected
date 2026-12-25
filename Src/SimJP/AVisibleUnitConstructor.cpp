// AVisibleUnit: construction and destruction.
#include "AActiveUnit.h"
#include "AGeomTemplate.h"
#include "AAnimatableObject.h"
#include "AUnitNNPerception.h"
#include "TNewDelete.h"

AVisibleUnit::AVisibleUnit()
    : m_pAnimatableObject(0), m_eSimLOD(static_cast<AUnitLOD>(0)), m_ppComponents(0), m_iNumComponents(0), m_eHashException(static_cast<AUnitHashException>(1)),
      m_pUnitHashRef(0), m_uiHashTimeStamp(0), m_pNNPerception(0), m_usSatisfiedDrives(0), m_bCollisionGeomDirty(true), m_pCollisionGeom(0),
      m_bAutoSerialiseComponents(true)
{
}

AVisibleUnit::~AVisibleUnit()
{
    delete m_pCollisionGeom;
    m_pCollisionGeom = 0;
    delete m_pAnimatableObject;
    m_pAnimatableObject = 0;
    delete m_pNNPerception;
    m_pNNPerception = 0;
}
