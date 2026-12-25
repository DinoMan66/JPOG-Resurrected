// AUnitSelection: selecting a unit and drawing the callouts.
#include "AUnitSelection.h"
#include "AGUISystem.h"
#include "AUnitFactoryUnitType.h"
#include "TGUIDisplayContext.h"
#include "TGUIFont.h"
#include "TGUIInterface.h"
#include "TGUIRectangle.h"
#include "TGUIScreenPaintEvent.h"
#include "TSystem.h"
#include "TNewDelete.h"

AUnitSelection::AUnitSelection()
    : m_eSelectionType(static_cast<UnitSelectionType>(0)), m_fTime(0.0f), m_bCalloutsEnabled(false), m_apActiveCallouts(10),
      m_oUnitSelectionEmitter(this), m_oUnitTargetEmitter(this)
{
}

AUnitSelection::~AUnitSelection()
{
    SetSelectedUnit(0);
}

void AUnitSelection::SetSelection(const AUnit* unit, UnitSelectionType type)
{
    if (unit != AUnit::GetUnitFromProxy(m_pSelectedUnit) || type != m_eSelectionType)
    {
        if (unit)
        {
            m_pSelectedUnit = unit->m_oProxy;
        }
        else
        {
            m_pSelectedUnit = 0;
        }
        m_eSelectionType = type;
        UpdateSelectionListeners();
    }
}

void AUnitSelection::SetTarget(const AUnit* unit, UnitSelectionType type)
{
    if (unit != AUnit::GetUnitFromProxy(m_pTargetedUnit) || type != m_eTargetType)
    {
        if (unit)
        {
            m_pTargetedUnit = unit->m_oProxy;
        }
        else
        {
            m_pTargetedUnit = 0;
        }
        m_eTargetType = type;
        UpdateTargetListeners();
    }
}

bool AUnitSelection::OnCreate()
{
    m_oPaintListener.Connect(AGUISystem::GetGUISystem()->GetScreen()->GetPaintEmitter(), this, RenderCallouts, 0);
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_pCalloutFont = AGUISystem::GetGUISystem()->GetGUIInterface()->FindFont(pool->Get("Jungle14"));
    return TTask::OnCreate();
}

bool __stdcall AUnitSelection::RenderCallouts(AUnitSelection* selection, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event)
{
    if (event->m_iPhase == 0 && selection->m_bCalloutsEnabled == true)
    {
        for (int i = selection->m_iNumActiveCallouts - 1; i >= 0; i--)
        {
            ACallout* callout = selection->m_apActiveCallouts[i];
            Toshi::TGUIRectangle rectangle(callout->m_iX, callout->m_iY, 0, 0);
            screen->GetDisplayContext()->DrawLabel(&rectangle, selection->m_pCalloutFont, callout->m_oColour, callout->m_oText, false);
        }
    }
    return true;
}

// The first unit of the walk is always taken, so this returns the unit itself.
AUnit* AUnitSelection::GetUnitGlobal(AUnit* unit, int direction)
{
    AUnit* other = unit;
    while (other)
    {
        if (other == unit || other->IsSelectable())
        {
            return other;
        }
        if (direction > 0)
        {
            other = other->Next();
        }
        else
        {
            other = other->Prev();
        }
    }
    return 0;
}

AUnit* AUnitSelection::GetUnitSameType(AUnit* unit, int direction)
{
    AUnit* other = direction > 0 ? unit->Next() : unit->Prev();
    while (other)
    {
        if (other == unit
            || (other->IsSelectable() && other->GetTypeInfo()->GetScreenName() == unit->GetTypeInfo()->GetScreenName()))
        {
            return other;
        }
        if (direction > 0)
        {
            other = other->Next();
        }
        else
        {
            other = other->Prev();
        }
    }
    return 0;
}
