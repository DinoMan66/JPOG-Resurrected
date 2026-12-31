// AUnitSelection: the colours by name.
#include "AUnitSelection.h"
#include "AUnit.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AUnitSelection::SetTargetColour(UnitSelectionColour colour)
{
    SetTargetColour(m_afSelectionColour[colour][0], m_afSelectionColour[colour][1], m_afSelectionColour[colour][2], m_afSelectionColour[colour][3]);
}

void AUnitSelection::SetSelectionColour(UnitSelectionColour colour)
{
    SetSelectionColour(m_afSelectionColour[colour][0], m_afSelectionColour[colour][1], m_afSelectionColour[colour][2], m_afSelectionColour[colour][3]);
}

bool AUnitSelection::OnUpdate(float deltaTime)
{
    m_fTime += deltaTime;
    if (m_pSelectedUnit.Get())
    {
        AUnit* unit = m_pSelectedUnit->GetUnit();
        if (unit == 0 || (unit->GetUnitFlags() & AUnit::UNITFLAG_DYING))
        {
            SetSelectedUnit(0);
        }
    }
    return true;
}

void AUnitSelection::SetSelectionColour(float red, float green, float blue, float alpha)
{
    g_oTheApp.GetRootTask()->GetGUISystem();
    m_oSelectionColour = Toshi::TGUIColour(red, green, blue, alpha);
    UpdateSelectionListeners();
}

void AUnitSelection::SetTargetColour(float red, float green, float blue, float alpha)
{
    g_oTheApp.GetRootTask()->GetGUISystem();
    m_oTargetColour = Toshi::TGUIColour(red, green, blue, alpha);
    UpdateTargetListeners();
}
