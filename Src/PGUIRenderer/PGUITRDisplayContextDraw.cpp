// PGUITRDisplayContext: colours, lines and rectangles, drawn with the sprite shader.
#include "PGUIRenderer.h"
#include "TGUIColour.h"
#include "TGUIRectangle.h"
#include "TSpriteShader.h"

using Toshi::TVector2;
using Toshi::TVector4;

static const float COLOUR_SCALE = 0.00392157f;      // 1 / 255
static const float PIXEL_CENTRE = -0.5f;

void PGUITRDisplayContext::PushModulateColour(const Toshi::TGUIColour& colour)
{
    if (++m_iModulateColourDepth < 16) {
        m_aModulateColours[m_iModulateColourDepth] = colour;
    }
    m_pShader->SetModulateColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

void PGUITRDisplayContext::PopModulateColour()
{
    m_iModulateColourDepth--;
    if (m_iModulateColourDepth < 0) {
        m_iModulateColourDepth = 0;
    }
    const Toshi::TGUIColour& colour = m_aModulateColours[m_iModulateColourDepth];
    m_pShader->SetModulateColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

void PGUITRDisplayContext::PushAdditiveColour(const Toshi::TGUIColour& colour)
{
    if (++m_iAdditiveColourDepth < 16) {
        m_aAdditiveColours[m_iAdditiveColourDepth] = colour;
    }
    m_pShader->SetAdditiveColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

void PGUITRDisplayContext::PopAdditiveColour()
{
    m_iAdditiveColourDepth--;
    if (m_iAdditiveColourDepth < 0) {
        m_iAdditiveColourDepth = 0;
    }
    const Toshi::TGUIColour& colour = m_aAdditiveColours[m_iAdditiveColourDepth];
    m_pShader->SetAdditiveColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

// Everything is drawn a little nearer than what was drawn before it
void PGUITRDisplayContext::DrawLine(int x1, int y1, int x2, int y2, const Toshi::TGUIColour& colour)
{
    m_pShader->SetColour(colour);
    m_pShader->RenderLine(TVector2(x1 + PIXEL_CENTRE + GetCurrentClip().GetX(), y1 + PIXEL_CENTRE + GetCurrentClip().GetY()),
                          TVector2(x2 + PIXEL_CENTRE + GetCurrentClip().GetX(), y2 + PIXEL_CENTRE + GetCurrentClip().GetY()), m_unkAB8);
    m_unkAB8--;
}

void PGUITRDisplayContext::Imp_DrawOutlineRectangle(int left, int top, int right, int bottom, const Toshi::TGUIColour& colour)
{
    m_pShader->SetColour(colour);
    m_pShader->RenderOutlineRectangle(TVector2(left + PIXEL_CENTRE + GetCurrentClip().GetX(), top + PIXEL_CENTRE + GetCurrentClip().GetY()),
                                      TVector2(right + PIXEL_CENTRE + GetCurrentClip().GetX(), bottom + PIXEL_CENTRE + GetCurrentClip().GetY()),
                                      m_unkAB8);
    m_unkAB8--;
}

void PGUITRDisplayContext::Imp_DrawFilledRectangle(int left, int top, int right, int bottom, const Toshi::TGUIColour& colour)
{
    m_pShader->SetColour(colour);
    m_pShader->RenderFilledRectangle(TVector2(left + PIXEL_CENTRE + GetCurrentClip().GetX(), top + PIXEL_CENTRE + GetCurrentClip().GetY()),
                                     TVector2(right + PIXEL_CENTRE + GetCurrentClip().GetX(), bottom + PIXEL_CENTRE + GetCurrentClip().GetY()),
                                     m_unkAB8);
    m_unkAB8--;
}

void PGUITRDisplayContext::InsertRectIntoMesh(PGUITRTextureFactory::Texture* texture, const Toshi::TGUIColour& colour, float x1, float y1,
                                              float x2, float y2, float depth, float u1, float v1, float u2, float v2,
                                              StripDirection direction)
{
    m_pShader->SetColour(colour);
    m_pShader->SetMaterial(texture->GetMaterial());
    int originX = GetCurrentClip().GetX();
    int originY = GetCurrentClip().GetY();
    m_pShader->RenderRectangle(x1 + PIXEL_CENTRE + originX, y1 + PIXEL_CENTRE + originY, x2 + PIXEL_CENTRE + originX,
                               y2 + PIXEL_CENTRE + originY, depth, u1, v1, u2, v2);
}

void PGUITRDisplayContext::FollowRectIntoMesh(PGUITRTextureFactory::Texture* texture, const Toshi::TGUIColour& colour, float x1, float y1,
                                              float x2, float y2, float depth, float u1, float v1, float u2, float v2,
                                              StripDirection direction)
{
    m_pShader->SetColour(colour);
    m_pShader->SetMaterial(texture->GetMaterial());
    int originX = GetCurrentClip().GetX();
    int originY = GetCurrentClip().GetY();
    m_pShader->RenderRectangle(x1 + PIXEL_CENTRE + originX, y1 + PIXEL_CENTRE + originY, x2 + PIXEL_CENTRE + originX,
                               y2 + PIXEL_CENTRE + originY, depth, u1, v1, u2, v2);
}
