// ATacMapState: the frame around the map.
#include "ATacMapState.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "TGUIDisplayContext.h"
#include "TGUIScreen.h"
#include "TGUIScreenPaintEvent.h"
#include "TMath.h"

extern Toshi::TVector3 g_8c58e4;       // the colour of the muster points on the map

// Fills the part of the screen that the dialog does not cover
bool ATacMapState::OnGUIPaintBorder(ATacMapState* state, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event)
{
    if (event->m_iPhase == 0)
    {
        Toshi::TGUIColour colour((unsigned char)0xFF, (unsigned char)0xDB, (unsigned char)0xD7, (unsigned char)0xCA);
        Toshi::TGUIWidget* widget = state->m_pDialog->GetGUIDialog();
        int bottom = screen->GetHeight() - widget->GetYPos() - widget->GetHeight();
        int right = screen->GetWidth() - widget->GetXPos() - widget->GetWidth();
        screen->GetDisplayContext()->Imp_DrawFilledRectangle(0, 0, screen->GetWidth(), widget->GetYPos(), colour);
        screen->GetDisplayContext()->Imp_DrawFilledRectangle(0, widget->GetYPos() + widget->GetHeight(), screen->GetWidth(), widget->GetYPos() + widget->GetHeight() + bottom, colour);
        screen->GetDisplayContext()->Imp_DrawFilledRectangle(0, widget->GetYPos(), widget->GetXPos(), widget->GetYPos() + widget->GetHeight(), colour);
        screen->GetDisplayContext()->Imp_DrawFilledRectangle(widget->GetXPos() + widget->GetWidth(), widget->GetYPos(), widget->GetXPos() + widget->GetWidth() + right, widget->GetYPos() + widget->GetHeight(), colour);
    }
    return true;
}

// Makes one pixel of the map orange (5 bits for each colour)
void ATacMapState::SetMusterOrange(unsigned int pixel)
{
    static unsigned int uiNumPixels = m_iMapWidth * m_iMapHeight;
    static const Toshi::TVector3* pColour = &g_8c58e4;
    static int iRed = Toshi::TMath::FloorToInt(pColour->x * 31.0f);
    static int iGreen = Toshi::TMath::FloorToInt(pColour->y * 31.0f);
    static int iBlue = Toshi::TMath::FloorToInt(pColour->z * 31.0f);
    if (pixel < uiNumPixels)
    {
        m_pusStaticPixels[pixel] = (iRed & 0x1F) << 10;
        m_pusStaticPixels[pixel] |= (iGreen & 0x1F) << 5;
        m_pusStaticPixels[pixel] |= iBlue & 0x1F;
        m_pusStaticPixels[pixel] |= 0x8000;
    }
}
