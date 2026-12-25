// AUnitHash: a grid of units for finding neighbours.
#include "AUnitHash.h"
#include "AUnit.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitHash)

const unsigned int AUnitHash::GetTimeStamp() const
{
    return m_uCurrentTimeStamp;
}

const int AUnitHash::HashMapY(int value)
{
    return value & 0x3F;
}

const int AUnitHash::HashMapX(int value)
{
    return value & 0x3F;
}

void AUnitHash::UnitHashCompareExplicitR(Toshi::TTask* task)
{
}

bool __stdcall AUnitHash::AllUnitsValid(AUnit*)
{
    return true;
}

AUnitHash::AUnitHash()
{
    m_pUnitManager = 0;
    m_fWidth = 0.0f;
    m_fHeight = 0.0f;
    m_iNumCellsX = 0;
    m_iNumCellsY = 0;
    m_fCellWidth = 0.0f;
    m_fCellHeight = 0.0f;
    m_fInvCellWidth = 0.0f;
    m_fInvCellHeight = 0.0f;
}

AUnitHash::~AUnitHash()
{
}

void AUnitHash::UnitRelease(AUnit& unit)
{
    AUnitHashRef* ref = unit.GetUnitHashRef();
    while (ref)
    {
        ref->GetList()->Remove(ref);
        m_oFreeRefs.InsertHead(ref);
        ref = ref->m_pNextRef;
    }
    unit.SetUnitHashRef(0);
}

AUnitHashRef* AUnitHash::CreateHashUnitRef(AUnit& unit, AUnitHashRef* next)
{
    if (!m_oFreeRefs.IsEmpty())
    {
        AUnitHashRef* ref = m_oFreeRefs.Head();
        m_oFreeRefs.Remove(ref);
        ref->m_pNextRef = next;
        ref->m_pUnit = &unit;
        return ref;
    }
    return new AUnitHashRef(unit, next);
}

void AUnitHash::UnitHashCompareExplicit(const Toshi::TVector3& position, float radius, unsigned int& index, bool all, unsigned int flags,
                                        bool(__stdcall* filter)(AUnit*))
{
    m_puiIndex = &index;
    m_bAll = all;
    m_uiFlags = flags;
    m_oPosition = position;
    m_fRadius = radius;
    m_bFull = false;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
    {
        if (!(it->GetUnitFlags() & AUnit::UNITFLAG_DYING) && (filter == 0 || filter(it.Get())) &&
            !UnitHashCompareUnit(it.Get(), m_oPosition, m_fRadius, m_bAll, *m_puiIndex, m_uiFlags))
        {
            m_bFull = true;
            return;
        }
    }
}

const unsigned int AUnitHash::UpdateTimeStamp()
{
    unsigned int next = m_uCurrentTimeStamp + 1;
    if (m_uCurrentTimeStamp > next)
    {
        // The counter has wrapped around: every unit starts again
        m_uCurrentTimeStamp = 1;
        if (m_pUnitManager)
        {
            m_pUnitManager->SetAllUnitTimeStamps(0);
        }
    }
    else
    {
        m_uCurrentTimeStamp = next;
    }
    return m_uCurrentTimeStamp;
}

unsigned int AUnitHash::m_uCurrentTimeStamp = 1;
