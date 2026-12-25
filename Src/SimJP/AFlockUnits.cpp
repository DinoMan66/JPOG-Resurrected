// AFlock: the units of the herd.
#include "AFlock.h"

AFlock::AFlock()
    : m_fCohesionRange(0.0f), m_fSeparationRange(0.0f), m_iMaxFlockSize(1), m_eMode(static_cast<FLOCK_MODES>(0)), m_ucNeeds(0), m_iNeedCount(0)
{
}

void AFlock::SetMaxFlockSize(int size)
{
    m_iMaxFlockSize = size;
    while (m_oFlockUnits.Count() > m_iMaxFlockSize)
    {
        m_oFlockUnits.Tail()->GetProxy()->m_pUnit->SetFlock(0);
        AFlockUnit* unit = m_oFlockUnits.RemoveTail();
        delete unit;
    }
}

bool AFlock::SetAlpha(unsigned int uid)
{
    if (m_oFlockUnits.Count() > 0)
    {
        AFlockUnit* unit = FindUnit(uid);
        if (unit)
        {
            SetAlphaColoring(m_oFlockUnits.Head(), false);
            m_oFlockUnits.Remove(unit);
            m_oFlockUnits.InsertHead(unit);
            SetAlphaColoring(unit, true);
            return true;
        }
    }
    return false;
}

const AUnit* AFlock::GetAlphaUnit()
{
    if (m_oFlockUnits.Count() == 0)
    {
        return 0;
    }
    return m_oFlockUnits.Head()->GetProxy() == 0 ? 0 : m_oFlockUnits.Head()->GetProxy()->m_pUnit;
}

bool AFlock::AddUnitInternal(unsigned int uid)
{
    if (FindUnit(uid) || m_oFlockUnits.Count() >= m_iMaxFlockSize)
    {
        return false;
    }
    m_oFlockUnits.InsertTail(new AFlockUnit(uid));
    return true;
}

bool AFlock::RemoveUnitInternal(unsigned int uid)
{
    AFlockUnit* unit = FindUnit(uid);
    if (unit)
    {
        bool alpha = false;
        if (unit == m_oFlockUnits.Head())
        {
            alpha = true;
            SetAlphaColoring(unit, false);
        }
        delete m_oFlockUnits.Remove(unit);
        if (alpha == true && m_oFlockUnits.Count() > 0)
        {
            if (m_oFlockUnits.Head()->GetProxy() != 0 && m_oFlockUnits.Head()->GetProxy()->m_pUnit)
            {
                SetAlpha(m_oFlockUnits.Head()->GetProxy()->m_pUnit->GetUID());
            }
        }
        return true;
    }
    return false;
}

bool AFlock::AddFlock(AFlock* flock)
{
    while (m_oFlockUnits.Count() < m_iMaxFlockSize && flock->m_oFlockUnits.Count() != 0)
    {
        AFlockUnit* unit = flock->m_oFlockUnits.RemoveTail();
        m_oFlockUnits.InsertTail(unit);
        unit->GetProxy()->m_pUnit->SetFlock(this);
    }
    return true;
}

AFlockUnit* AFlock::FindUnit(unsigned int uid)
{
    for (Toshi::TNodeList<AFlockUnit>::Iterator it = m_oFlockUnits.Begin(); it != Toshi::TNodeList<AFlockUnit>::Iterator(m_oFlockUnits.End()); ++it)
    {
        AUnit* unit = it->GetProxy() != 0 ? it->GetProxy()->m_pUnit : 0;
        if (unit && uid == unit->GetUID())
        {
            return it.Get();
        }
    }
    return 0;
}
