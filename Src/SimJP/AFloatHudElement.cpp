// AFloatHudElement: a floating element of the heads-up display.
#include "AFloatHudElement.h"
#include "TNewDelete.h"
#include "TGUIRectangle.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFloatHudElement)

void AFloatHudElement::SetSize(int width, int height)
{
}

void AFloatHudElement::SetPosition(int x, int y)
{
}

void AFloatHudElement::OnChangeVisibility(bool visible)
{
}

void AFloatHudElement::Imp_UpdateAesthetics(float deltaTime)
{
}

void AFloatHudElement::Imp_Update(float deltaTime)
{
}

void AFloatHudElement::GetPosition(int& x, int& y) const
{
    x = 0;
    y = 0;
}

int AFloatHudElement::GetHeight() const
{
    return f5ae8a0();
}

void AFloatHudElement::GetBBox(Toshi::TGUIRectangle& rect) const
{
    int width = f5ae8c0();
    int height = f5ae8a0();
    rect.m_iX = 0;
    rect.m_iY = 0;
    rect.m_iWidth = width;
    rect.m_iHeight = height;
}

int AFloatHudElement::GetWidth() const
{
    return f5ae8c0();
}
