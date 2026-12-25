// AGraphHudElement: a graph on the HUD.
#include "AGraphHudElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGraphHudElement)

void AGraphHudElement::SetSize(int width, int height)
{
}

int AGraphHudElement::GetHeight() const
{
    return m_iHeight;
}

void AGraphHudElement::SetRange(float minimum, float maximum)
{
    m_fMinimum = minimum;
    m_fMaximum = maximum;
}

void AGraphHudElement::SetPosition(int x, int y)
{
    m_iPosX = x;
    m_iPosY = y;
}

void AGraphHudElement::GetPosition(int& x, int& y) const
{
    x = m_iPosX;
    y = m_iPosY;
}

void AGraphHudElement::GetBBox(Toshi::TGUIRectangle& rect) const
{
    rect = Toshi::TGUIRectangle(m_iPosX, m_iPosY, m_iWidth, m_iHeight);
}

int AGraphHudElement::GetWidth() const
{
    return m_iWidth;
}
