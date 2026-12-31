// PGUITRDisplayContext: colours, lines and rectangles, drawn with the sprite shader.
#include "PGUIRenderer.h"
#include "TMath.h"
#include <math.h>
#include "TGUIColour.h"
#include "TGUIFont.h"
#include "TGUIFontGlyph.h"
#include "TGUIRectangle.h"
#include "TSpriteShader.h"
#include "TGUITextureSection.h"
#include "TLString.h"
#include "TCString.h"

using Toshi::TMath;
using Toshi::TSpriteShader;
using Toshi::TVector2;
using Toshi::TVector4;

static const float COLOUR_SCALE = 0.00392157f;      // 1 / 255
static const float PIXEL_CENTRE = -0.5f;

void PGUITRDisplayContext::PushModulateColour(const Toshi::TGUIColour& colour)
{
    m_oModulateColours.Push(colour);
    m_pShader->SetModulateColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

void PGUITRDisplayContext::PopModulateColour()
{
    m_oModulateColours.Pop();
    const Toshi::TGUIColour& colour = m_oModulateColours.Top();
    m_pShader->SetModulateColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

void PGUITRDisplayContext::PushAdditiveColour(const Toshi::TGUIColour& colour)
{
    m_oAdditiveColours.Push(colour);
    m_pShader->SetAdditiveColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

void PGUITRDisplayContext::PopAdditiveColour()
{
    m_oAdditiveColours.Pop();
    const Toshi::TGUIColour& colour = m_oAdditiveColours.Top();
    m_pShader->SetAdditiveColour(TVector4(colour.GetRed() * COLOUR_SCALE, colour.GetGreen() * COLOUR_SCALE,
                                          colour.GetBlue() * COLOUR_SCALE, colour.GetAlpha() * COLOUR_SCALE));
}

// Everything is drawn a little nearer than what was drawn before it

// The quarter of the circle that an angle lies in. The quarters are turned by 45 degrees, so that each of them meets one side of the
// texture's rectangle.
static inline int GetPieQuadrant(float angle)
{
    if (angle >= 7.0f * TMath::PI * 0.25f || angle <= TMath::PI * 0.25f)
        return 0;
    if (angle <= 3.0f * TMath::PI * 0.25f)
        return 1;
    if (angle <= 5.0f * TMath::PI * 0.25f)
        return 2;
    return 3;
}

// Draws the triangle between the centre of the pie and the side of the rectangle that belongs to the quadrant.
static inline void RenderPieWedge(TSpriteShader* shader, int quadrant, float startAngle, float endAngle, float x, float y, float width,
                                  float height, float centreU, float centreV, float textureWidth, float textureHeight, float depth,
                                  float* textureCoordinates)
{
    float corners[6];
    if (startAngle < 0.0f)
        startAngle += 2.0f * TMath::PI;
    if (endAngle < 0.0f)
        endAngle += 2.0f * TMath::PI;
    corners[0] = 0.0f;
    corners[1] = 0.0f;
    if (quadrant == 0) {
        corners[2] = 1.0f;
        corners[3] = tan(endAngle);
        corners[4] = 1.0f;
        corners[5] = tan(startAngle);
    } else if (quadrant == 1) {
        corners[2] = -tan(endAngle - TMath::PI * 0.5f);
        corners[3] = 1.0f;
        corners[4] = -tan(startAngle - TMath::PI * 0.5f);
        corners[5] = 1.0f;
    } else if (quadrant == 2) {
        corners[2] = -1.0f;
        corners[3] = -tan(endAngle - TMath::PI);
        corners[4] = -1.0f;
        corners[5] = -tan(startAngle - TMath::PI);
    } else {
        corners[2] = tan(endAngle - 3.0f * TMath::PI * 0.5f);
        corners[3] = -1.0f;
        corners[4] = tan(startAngle - 3.0f * TMath::PI * 0.5f);
        corners[5] = -1.0f;
    }
    float positions[6];
    positions[0] = corners[0] * (width * 0.5f) + x;
    positions[1] = corners[1] * (height * 0.5f) + y;
    positions[2] = corners[2] * (width * 0.5f) + x;
    positions[3] = corners[3] * (height * 0.5f) + y;
    positions[4] = corners[4] * (width * 0.5f) + x;
    positions[5] = corners[5] * (height * 0.5f) + y;
    textureCoordinates[0] = (corners[0] * (width * 0.5f) + centreU) * (1.0f / textureWidth);
    textureCoordinates[1] = (corners[1] * (height * 0.5f) + centreV) * (1.0f / textureHeight);
    textureCoordinates[2] = (corners[2] * (width * 0.5f) + centreU) * (1.0f / textureWidth);
    textureCoordinates[3] = (corners[3] * (height * 0.5f) + centreV) * (1.0f / textureHeight);
    textureCoordinates[4] = (corners[4] * (width * 0.5f) + centreU) * (1.0f / textureWidth);
    textureCoordinates[5] = (corners[5] * (height * 0.5f) + centreV) * (1.0f / textureHeight);
    shader->RenderRectangle(positions[0], positions[1], positions[2], positions[3], positions[4], positions[5], depth,
                            textureCoordinates[0], textureCoordinates[1], textureCoordinates[2], textureCoordinates[3],
                            textureCoordinates[4], textureCoordinates[5]);
}

// Draws the part of the texture between two angles around its centre, one triangle for each quadrant that the pie touches.
void PGUITRDisplayContext::DrawTexturePie(const Toshi::TGUITextureSection* section, const Toshi::TGUIColour& colour, int x, int y,
                                          float startAngle, float endAngle)
{
    TMath::NormaliseAngle(startAngle);
    TMath::NormaliseAngle(endAngle);
    if (startAngle < 0.0f)
        startAngle += 2.0f * TMath::PI;
    if (endAngle < 0.0f)
        endAngle += 2.0f * TMath::PI;
    int startQuadrant = GetPieQuadrant(startAngle);
    int endQuadrant = GetPieQuadrant(endAngle);
    int lastQuadrant = endQuadrant;
    if (startAngle > endAngle)
        lastQuadrant += 4;
    PGUITRTextureFactory::Texture* texture = m_pTextureFactory->GetTexture(section->GetTexture());
    unsigned short sectionX;
    unsigned short sectionY;
    unsigned short sectionWidth;
    unsigned short sectionHeight;
    section->GetBBox(sectionX, sectionY, sectionWidth, sectionHeight, GetCurrentTime());
    float width = sectionWidth;
    float height = sectionHeight;
    float textureWidth = texture->GetWidth();
    float textureHeight = texture->GetHeight();
    float depth = m_unkAB8;
    float textureCoordinates[6] = {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};
    float centreU = width * 0.5f + sectionX;
    float centreV = height * 0.5f + sectionY;
    m_pShader->SetColour(colour);
    m_pShader->SetMaterial(texture->GetMaterial());
    float centreX = x + PIXEL_CENTRE + GetCurrentClip().GetX();
    float centreY = y + PIXEL_CENTRE + GetCurrentClip().GetY();
    if (lastQuadrant == startQuadrant) {
        if (startQuadrant == 0) {
            RenderPieWedge(m_pShader, startQuadrant, startAngle, 2.0f * TMath::PI + endAngle, centreX, centreY, width, height, centreU,
                           centreV, textureWidth, textureHeight, depth, textureCoordinates);
        } else {
            RenderPieWedge(m_pShader, startQuadrant, startAngle, endAngle, centreX, centreY, width, height, centreU, centreV,
                           textureWidth, textureHeight, depth, textureCoordinates);
        }
    } else {
        RenderPieWedge(m_pShader, startQuadrant, startAngle, (startQuadrant * 2.0f + 1.0f) * TMath::PI * 0.25f, centreX, centreY,
                       width, height, centreU, centreV, textureWidth, textureHeight, depth, textureCoordinates);
        RenderPieWedge(m_pShader, lastQuadrant & 3, (endQuadrant * 2.0f - 1.0f) * TMath::PI * 0.25f, endAngle, centreX, centreY,
                       width, height, centreU, centreV, textureWidth, textureHeight, depth, textureCoordinates);
        for (int i = startQuadrant + 1; i < lastQuadrant; i++) {
            // The original's angles are a quarter too far here: the tangents only change sign, so the triangle's corners swap.
            int quadrant = i & 3;
            RenderPieWedge(m_pShader, quadrant, (quadrant * 2.0f + 1.0f) * TMath::PI * 0.25f,
                           (quadrant * 2.0f + 3.0f) * TMath::PI * 0.25f, centreX, centreY, width, height, centreU, centreV,
                           textureWidth, textureHeight, depth, textureCoordinates);
        }
    }
    m_unkAB8--;
}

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

// Repeats the section over the rectangle. With alignment 0 the tiles are centred, with 1 they start at the left or
// top edge, with 2 they end at the right or bottom edge and with 3 one copy is stretched.
void PGUITRDisplayContext::Imp_DrawTextureSection(const Toshi::TGUITextureSection* section, const Toshi::TGUIColour& colour, int x, int y,
                                                  int width, int height, Toshi::TGUIAlignment alignX, Toshi::TGUIAlignment alignY)
{
    unsigned short sectionX;
    unsigned short sectionY;
    unsigned short sectionWidth;
    unsigned short sectionHeight;
    section->GetBBox(sectionX, sectionY, sectionWidth, sectionHeight, GetCurrentTime());
    int tileWidth = sectionWidth;
    int tilesX = width / tileWidth;
    int tileHeight = sectionHeight;
    int tilesY = height / tileHeight;
    int offsetX = 0;
    int offsetY = 0;
    switch (alignX) {
    case 0:
        offsetX = (width % tileWidth) / 2;
        if (tilesX > 0 && (tilesX & 1)) {
            offsetX += tileWidth / 2;
        }
        break;
    case 1:
        offsetX = 0;
        break;
    case 2:
        offsetX = width % tileWidth;
        break;
    case 3:
        offsetX = -1;
        break;
    }
    switch (alignY) {
    case 0:
        offsetY = (height % tileHeight) / 2;
        if (tilesY > 0 && (tilesY & 1)) {
            offsetY += tileHeight / 2;
        }
        break;
    case 1:
        offsetY = 0;
        break;
    case 2:
        offsetY = height % tileHeight;
        break;
    case 3:
        offsetY = -1;
        break;
    }
    RenderTexture(section, colour, x, y, width, height, offsetX, offsetY);
    m_unkAB8--;
}

// The character that stands for one that the font does not have
static const unsigned short DEFAULT_CHARACTER = 0x2400;

void PGUITRDisplayContext::DrawLabel(const Toshi::TGUIRectangle* rect, const Toshi::TGUIFont* font, const Toshi::TGUIColour& colour,
                                     const Toshi::TWString& text, bool wrap)
{
    int x = rect->GetX();
    int y = rect->GetY();
    m_pFontFactory->GetFont(font->GetFontID());
    int depth = m_unkAB8 - 1;
    Toshi::TGUIFontGlyph* defaultGlyph = font->GetGlyph(DEFAULT_CHARACTER);
    for (int i = 0; i < text.Length(); i++)
    {
        unsigned short character = text[i];
        Toshi::TGUIFontGlyph* glyph;
        if (font->IsCharacterDefined(character))
        {
            glyph = font->GetGlyph(character);
        }
        else
        {
            if (defaultGlyph == 0 || character == '\r' || character == '\n')
            {
                continue;
            }
            glyph = defaultGlyph;
        }
        PGUITRTextureFactory::Texture* texture = m_pTextureFactory->GetTexture(glyph->GetTexture());
        float textureWidth = texture->GetWidth();
        float textureHeight = texture->GetHeight();
        float scaleU = 1.0f / textureWidth;
        float scaleV = 1.0f / textureHeight;
        float u1 = glyph->GetX() * scaleU;
        float v1 = glyph->GetY() * scaleV;
        float u2 = (glyph->GetX() + glyph->GetWidth() + 1) * scaleU;
        float v2 = (glyph->GetY() + glyph->GetHeight() + 1) * scaleV;
        float left = x;
        float height = glyph->GetHeight();
        float top = static_cast<float>(y) + static_cast<float>(font->GetFontHeight()) - height + glyph->GetBaseline();
        float right = left + glyph->GetWidth();
        float bottom = height + top;
        InsertRectIntoMesh(texture, colour, left, top, right, bottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        x += glyph->GetWidth() + font->GetSpacing() + glyph->GetKerningLeft() + glyph->GetKerningRight();
    }
    m_unkAB8 -= 2;
}

// The same with a border: its position moves every character and its size makes every character larger.
void PGUITRDisplayContext::DrawLabel(const Toshi::TGUIRectangle* rect, const Toshi::TGUIFont* font, const Toshi::TGUIColour& colour,
                                     const Toshi::TLString& text, const Toshi::TGUIRectangle* border)
{
    int x = rect->GetX();
    int y = rect->GetY();
    m_pFontFactory->GetFont(font->GetFontID());
    int depth = m_unkAB8 - 1;
    int borderX = border->GetX();
    int borderY = border->GetY() + font->GetFontHeight();
    Toshi::TGUIFontGlyph* defaultGlyph = font->GetGlyph(DEFAULT_CHARACTER);
    for (int i = 0; i < text->Length(); i++)
    {
        unsigned short character = (*text)[i];
        Toshi::TGUIFontGlyph* glyph;
        if (font->IsCharacterDefined(character))
        {
            glyph = font->GetGlyph(character);
        }
        else
        {
            if (defaultGlyph == 0 || character == '\r' || character == '\n')
            {
                continue;
            }
            glyph = defaultGlyph;
        }
        PGUITRTextureFactory::Texture* texture = m_pTextureFactory->GetTexture(glyph->GetTexture());
        float textureWidth = texture->GetWidth();
        float textureHeight = texture->GetHeight();
        float scaleU = 1.0f / textureWidth;
        float scaleV = 1.0f / textureHeight;
        float u1 = glyph->GetX() * scaleU;
        float v1 = glyph->GetY() * scaleV;
        float u2 = (glyph->GetX() + glyph->GetWidth() + 1) * scaleU;
        float v2 = (glyph->GetY() + glyph->GetHeight() + 1) * scaleV;
        float left = static_cast<float>(borderX) + static_cast<float>(x);
        float height = glyph->GetHeight();
        float top = static_cast<float>(y) + static_cast<float>(borderY) - height + glyph->GetBaseline();
        float right = static_cast<float>(border->GetWidth()) + static_cast<float>(glyph->GetWidth()) + left;
        float bottom = height + static_cast<float>(border->GetHeight()) + top;
        InsertRectIntoMesh(texture, colour, left, top, right, bottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        x += glyph->GetWidth() + font->GetSpacing() + glyph->GetKerningLeft() + glyph->GetKerningRight();
    }
    m_unkAB8 -= 2;
}
