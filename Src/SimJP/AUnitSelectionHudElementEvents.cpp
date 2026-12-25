// AUnitSelectionHudElement: the events of the selection and the screen.
#include "AUnitSelectionHudElement.h"
#include "AUnit.h"
#include "TGUIScreen.h"
#include "TGUIScreenPaintEvent.h"

bool AUnitSelectionHudElement::OnUnitSelection(AUnitSelectionHudElement* element, AUnitSelection* selection, AUnitSelection::UnitSelectionEvent* event)
{
    element->ResetSelection();
    if (event->GetUnit().Get() != 0 && event->GetUnit()->GetUnit() != 0)
    {
        if (event->GetType() == 2)
        {
            element->AddBoxSelectionUnit(event->GetUnit(), event->GetColour(), m_scoEmpty);
        }
    }
    return true;
}

bool AUnitSelectionHudElement::OnGuiPaint(Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event)
{
    Toshi::TGUIDisplayContext* context = screen->GetDisplayContext();
    for (Toshi::TArray<SelectedItem>::Iterator it = m_oSelectedItems.Begin(); it != m_oSelectedItems.End(); ++it)
    {
        if (it->m_iType == 1)
        {
            DrawSelectionBoxItem(*it, *context);
        }
    }
    return true;
}
