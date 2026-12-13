// AFlock: a herd of dinosaurs that move together.
#include "AFlock.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFlock)

AUnit* AFlock::GetFlockTarget()
{
    if (m_pTargetProxy != 0)
    {
        return m_pTargetProxy->m_pUnit;
    }
    return 0;
}

bool AFlock::GetFlockNeed(unsigned char need) const
{
    if ((m_ucNeeds & need) != 0)
    {
        return true;
    }
    return false;
}

void AFlock::SetSeparationRange(float range)
{
    m_fSeparationRange = range;
}

void AFlock::SetCohesionRange(float range)
{
    m_fCohesionRange = range;
}

void AFlock::SetFlockMode(FLOCK_MODES mode)
{
    m_eMode = mode;
}

void AFlock::RenderDebugData()
{
}

Toshi::TNodeList<AFlockUnit>& AFlock::GetFlockUnits()
{
    return m_oFlockUnits;
}

int AFlock::GetNeedCount() const
{
    return m_iNeedCount;
}

const Toshi::TVector3& AFlock::GetAlignmentDir()
{
    return m_oAlignmentDir;
}

bool AFlock::IsFlockFull() const
{
    return m_oFlockUnits.Count() >= m_iMaxFlockSize;
}

int AFlock::GetFlockSize() const
{
    return m_oFlockUnits.Count();
}

AFlock::FLOCK_MODES AFlock::GetFlockMode() const
{
    return m_eMode;
}

int AFlock::GetMaxFlockSize() const
{
    return m_iMaxFlockSize;
}

float AFlock::GetFlockRadius() const
{
    return m_fFlockRadius;
}

float AFlock::GetSeparationRange() const
{
    return m_fSeparationRange;
}

bool AFlock::Create(AFlock::FLOCK_MODES mode, float cohesionRange, float separationRange, float range, int size)
{
    m_eMode = mode;
    m_fCohesionRange = cohesionRange;
    m_fSeparationRange = separationRange;
    m_fFlockRadius = range;
    m_iMaxFlockSize = size;
    return true;
}

float AFlock::GetCohesionRange() const
{
    return m_fCohesionRange;
}

void AFlock::ClearFlockTarget()
{
    m_pTargetProxy = 0;
}

void AFlock::SetFlockTarget(unsigned int uid)
{
    AUnitManager::ms_pSingleton->m_oUIDMap.Retrieve(uid, m_pTargetProxy);
}
