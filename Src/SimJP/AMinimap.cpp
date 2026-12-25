// AMinimap: the small map in the corner of the screen.
#include "AMinimap.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMinimap)

void AMinimap::SetSize(int width, int height)
{
}

int AMinimap::GetHeight() const
{
    return m_usHeight;
}

void AMinimap::AddSaveIcon(const Toshi::TWString& name, int x, int y, bool visible)
{
}

void AMinimap::SetPosition(int x, int y)
{
    m_sPosX = x;
    m_sPosY = y;
}

void AMinimap::GetPosition(int& x, int& y) const
{
    x = m_sPosX;
    y = m_sPosY;
}

void AMinimap::GetBBox(Toshi::TGUIRectangle& rect) const
{
    rect = Toshi::TGUIRectangle(m_sPosX, m_sPosY, m_usWidth, m_usHeight);
}

int AMinimap::GetWidth() const
{
    return m_usWidth;
}
