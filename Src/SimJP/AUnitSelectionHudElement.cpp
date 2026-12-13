// AUnitSelectionHudElement: the heads-up display of the selected unit.
#include "AUnitSelectionHudElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitSelectionHudElement)

void AUnitSelectionHudElement::SetSize(int width, int height)
{
}

void AUnitSelectionHudElement::SetPosition(int x, int y)
{
}

int AUnitSelectionHudElement::GetHeight() const
{
    return 0;
}

int AUnitSelectionHudElement::GetWidth() const
{
    return 0;
}

void AUnitSelectionHudElement::GetPosition(int& x, int& y) const
{
    x = -1;
    y = -1;
}

bool AUnitSelectionHudElement::OnWorldRender(Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event)
{
    return true;
}

void AUnitSelectionHudElement::GetBBox(Toshi::TGUIRectangle& rect) const
{
    rect.m_iX = 0;
    rect.m_iY = 0;
    rect.m_iWidth = 0;
    rect.m_iHeight = 0;
}

Toshi::TListener<AUnitSelectionHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent>& AUnitSelectionHudElement::GetUnitSelectionListener()
{
    return m_oUnitSelectionListener;
}
