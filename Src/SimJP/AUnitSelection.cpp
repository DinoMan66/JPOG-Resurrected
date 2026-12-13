// AUnitSelection: the player's currently selected unit.
#include "AUnitSelection.h"
#include "TNewDelete.h"

extern bool g_84df50;

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitSelection)

AUnitSelection::UnitSelectionEvent::UnitSelectionEvent(Toshi::TManagedPtr<AUnitProxy> unit, UnitSelectionType type, const Toshi::TGUIColour& colour)
    : m_oUnit(unit), m_eType(type), m_oColour(colour)
{
}

Toshi::TGUIColour AUnitSelection::UnitSelectionEvent::GetColour()
{
    return m_oColour;
}

AUnitSelection::UnitSelectionType AUnitSelection::UnitSelectionEvent::GetType()
{
    return m_eType;
}

Toshi::TManagedPtr<AUnitProxy> AUnitSelection::UnitSelectionEvent::GetUnit()
{
    return m_oUnit;
}

bool AUnitSelection::IsCalloutEnabled() const
{
    return m_bCalloutsEnabled;
}

void AUnitSelection::EnableCallouts(bool enable)
{
    m_bCalloutsEnabled = enable;
    m_unk368 = 0;
}

Toshi::TEmitter<AUnitSelection, AUnitSelection::UnitSelectionEvent>& AUnitSelection::GetUnitTargetEmitter()
{
    return m_oUnitTargetEmitter;
}

Toshi::TEmitter<AUnitSelection, AUnitSelection::UnitSelectionEvent>& AUnitSelection::GetUnitSelectionEmitter()
{
    return m_oUnitSelectionEmitter;
}

AUnit* AUnitSelection::GetPrevNearestUnit(AUnit* unit)
{
    return GetUnitNearest(unit, -1);
}

AUnit* AUnitSelection::GetNextNearestUnit(AUnit* unit)
{
    return GetUnitNearest(unit, 1);
}

AUnit* AUnitSelection::GetPrevUnitSameType(AUnit* unit)
{
    return GetUnitSameType(unit, -1);
}

AUnit* AUnitSelection::GetNextUnitSameType(AUnit* unit)
{
    return GetUnitSameType(unit, 1);
}

AUnit* AUnitSelection::GetPrevUnit(AUnit* unit)
{
    return GetUnitGlobal(unit, 1);
}

AUnit* AUnitSelection::GetNextUnit(AUnit* unit)
{
    return GetUnitGlobal(unit, 1);
}

void AUnitSelection::SetStateUpdatedNeeded()
{
    g_84df50 = true;
}

void AUnitSelection::SelectPrevUnit()
{
    f5272a0(GetUnitGlobal, -1);
}

void AUnitSelection::SelectNextUnit()
{
    f5272a0(GetUnitGlobal, 1);
}

void AUnitSelection::SelectPrevUnitSameType()
{
    f5272a0(GetUnitSameType, -1);
}

void AUnitSelection::SelectNextUnitSameType()
{
    f5272a0(GetUnitSameType, 1);
}

void AUnitSelection::SelectPrevUnitNearest()
{
    f5272a0(GetUnitNearest, -1);
}

void AUnitSelection::SelectNextUnitNearest()
{
    f5272a0(GetUnitNearest, 1);
}

AUnit* AUnitSelection::GetSelectedUnit()
{
    if (m_pSelectedUnit != 0 && m_pSelectedUnit->m_pUnit != 0 && (m_pSelectedUnit->m_pUnit->GetUnitFlags() & AUnit::UNITFLAG_DYING) == 0)
    {
        return m_pSelectedUnit->m_pUnit;
    }
    return 0;
}

void AUnitSelection::GetSelectedUnit(Toshi::TManagedPtr<AUnitProxy>& unit)
{
    unit = m_pSelectedUnit;
}

void AUnitSelection::SetSelectionType(UnitSelectionType type)
{
    m_eSelectionType = type;
    f5274e0();
}

void AUnitSelection::f5272a0(GetUnitFunction getUnit, int direction)
{
    AUnit* current = m_pSelectedUnit == 0 ? 0 : m_pSelectedUnit->m_pUnit;
    if (current != 0)
    {
        AUnit* next = getUnit(current, direction);
        if (next != 0)
        {
            f526950(next);
        }
    }
}
