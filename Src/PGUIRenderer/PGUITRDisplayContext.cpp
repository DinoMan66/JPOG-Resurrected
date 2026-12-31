// GUI display context: class functions and accessors.
#define TSTACK_STARTS_EMPTY
#include "PGUIRenderer.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "TMath.h"
#include "TSpriteShader.h"
#include "TLString.h"
#include "TRenderContext.h"

using Toshi::TClass;
using Toshi::TMath;
using Toshi::TObject;
using Toshi::TPCString;

void __stdcall PGUITRDisplayContext::DeinitialiseStatic()
{
}

void __stdcall PGUITRDisplayContext::InitialiseStatic()
{
}

TObject* __stdcall PGUITRDisplayContext::CreateObjectInPlace(void* p)
{
    return new (p) PGUITRDisplayContext;
}

TObject* __stdcall PGUITRDisplayContext::CreateObject()
{
    return new PGUITRDisplayContext;
}

TClass& PGUITRDisplayContext::GetClass() const
{
    return m_sClass;
}

float PGUITRDisplayContext::GetDepthIncrement()
{
    return ms_fDepthIncrement;
}

float PGUITRDisplayContext::GetFrontDepth()
{
    return ms_fFrontDepth;
}

float PGUITRDisplayContext::GetBackDepth()
{
    return ms_fBackDepth;
}

void PGUITRDisplayContext::DrawPostpone()
{
}

void PGUITRDisplayContext::EndPostpone()
{
}

void PGUITRDisplayContext::BeginPostpone()
{
}

PGUITRFontFactory* PGUITRDisplayContext::GetFontFactory()
{
    return m_pFontFactory;
}

PGUITRTextureFactory* PGUITRDisplayContext::GetTextureFactory()
{
    return m_pTextureFactory;
}

float PGUITRDisplayContext::GetScaleY() const
{
    return m_fScaleY;
}

float PGUITRDisplayContext::GetScaleX() const
{
    return m_fScaleX;
}

Toshi::TRenderInterface* PGUITRDisplayContext::GetRenderInterface() const
{
    return m_pRenderInterface.Get();
}

void PGUITRDisplayContext::MirrorUV(float& u1, float& v1, float& u2, float& v2, bool mirrorU, bool mirrorV)
{
    if (mirrorU)
    {
        float u = u1;
        u1 = u2;
        u2 = u;
    }
    if (mirrorV)
    {
        float v = v1;
        v1 = v2;
        v2 = v;
    }
}

// Fills the rectangle with copies of the picture, in strips along its longer side. RenderComplex draws what does not fit a
// whole number of times. An offset of -1 stretches one copy over that side.
void PGUITRDisplayContext::RenderTexture(const Toshi::TGUITextureSection* section, const Toshi::TGUIColour& colour, int x, int y,
                                         int width, int height, int offsetX, int offsetY)
{
    if (section == 0) {
        return;
    }
    unsigned short sectionX;
    unsigned short sectionY;
    unsigned short sectionWidth;
    unsigned short sectionHeight;
    section->GetBBox(sectionX, sectionY, sectionWidth, sectionHeight, GetCurrentTime());
    if (width % sectionWidth != 0 || height % sectionHeight != 0) {
        RenderComplex(section, colour, x, y, width, height, offsetX, offsetY);
        return;
    }
    PGUITRTextureFactory::Texture* texture = m_pTextureFactory->GetTexture(section->GetTexture());
    float textureWidth = texture->GetWidth();
    float textureHeight = texture->GetHeight();
    int tilesX = width / sectionWidth;
    int tilesY = height / sectionHeight;
    float scaleU = 1.0f / textureWidth;
    float scaleV = 1.0f / textureHeight;
    float u1 = sectionX * scaleU;
    float v1 = sectionY * scaleV;
    float u2 = (sectionX + sectionWidth) * scaleU;
    float v2 = (sectionY + sectionHeight) * scaleV;
    MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
    if (offsetX == -1) {
        tilesX = 1;
        sectionWidth = width;
    }
    if (offsetY == -1) {
        tilesY = 1;
        sectionHeight = height;
    }
    float depth = m_unkAB8;
    float left = x;
    float top = y;
    float tileWidth = sectionWidth;
    float tileHeight = sectionHeight;
    if (tilesX < tilesY) {
        float right = left + tileWidth;
        for (int i = 0; i < tilesX; i++) {
            float tileTop = top;
            float tileBottom = top + tileHeight;
            InsertRectIntoMesh(texture, colour, left, tileTop, right, tileBottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(1));
            for (int j = 1; j < tilesY; j++) {
                tileTop += tileHeight;
                tileBottom += tileHeight;
                FollowRectIntoMesh(texture, colour, left, tileTop, right, tileBottom, depth, u1, v1, u2, v2,
                                   static_cast<StripDirection>(1));
            }
            left += tileWidth;
            right += tileWidth;
        }
    } else {
        float bottom = top + tileHeight;
        for (int row = 0; row < tilesY; row++) {
            float tileLeft = left;
            float tileRight = left + tileWidth;
            InsertRectIntoMesh(texture, colour, tileLeft, top, tileRight, bottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
            for (int column = 1; column < tilesX; column++) {
                tileLeft += tileWidth;
                tileRight += tileWidth;
                FollowRectIntoMesh(texture, colour, tileLeft, top, tileRight, bottom, depth, u1, v1, u2, v2,
                                   static_cast<StripDirection>(0));
            }
            top += tileHeight;
            bottom += tileHeight;
        }
    }
}

// Tiles that start at an offset: whole copies in the middle, the parts that are left over along the four edges and in the four
// corners. A negative offset stretches one copy over that side.
void PGUITRDisplayContext::RenderComplex(const Toshi::TGUITextureSection* section, const Toshi::TGUIColour& colour, int x, int y,
                                         int width, int height, int offsetX, int offsetY)
{
    PGUITRTextureFactory::Texture* texture = m_pTextureFactory->GetTexture(section->GetTexture());
    float textureWidth = texture->GetWidth();
    float textureHeight = texture->GetHeight();
    unsigned short sectionX;
    unsigned short sectionY;
    unsigned short sectionWidth;
    unsigned short sectionHeight;
    section->GetBBox(sectionX, sectionY, sectionWidth, sectionHeight, GetCurrentTime());
    int tileWidth = TMath::Min(static_cast<int>(sectionWidth), width);
    int tileHeight = TMath::Min(static_cast<int>(sectionHeight), height);
    int tilesX;
    int restX;
    if (offsetX < 0) {
        tilesX = 1;
        offsetX = 0;
        tileWidth = width;
        restX = 0;
    } else {
        tilesX = (width - offsetX) / sectionWidth;
        restX = width - tilesX * sectionWidth - offsetX;
    }
    int tilesY;
    int restY;
    if (offsetY < 0) {
        tilesY = 1;
        offsetY = 0;
        tileHeight = height;
        restY = 0;
    } else {
        tilesY = (height - offsetY) / sectionHeight;
        restY = height - tilesY * sectionHeight - offsetY;
    }
    int left = x + offsetX;
    int top = y + offsetY;
    float depth = m_unkAB8;
    float u1;
    float v1;
    float u2;
    float v2;
    u1 = sectionX * (1.0f / textureWidth);
    v1 = sectionY * (1.0f / textureHeight);
    u2 = (sectionX + sectionWidth) * (1.0f / textureWidth);
    v2 = (sectionY + sectionHeight) * (1.0f / textureHeight);
    MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
    if (tilesX < tilesY) {
        float columnLeft = left;
        float columnRight = columnLeft + tileWidth;
        for (int i = 0; i < tilesX; i++) {
            float tileTop = top;
            float tileBottom = tileTop + tileHeight;
            InsertRectIntoMesh(texture, colour, columnLeft, tileTop, columnRight, tileBottom, depth, u1, v1, u2, v2,
                               static_cast<StripDirection>(1));
            for (int j = 1; j < tilesY; j++) {
                tileTop += tileHeight;
                tileBottom += tileHeight;
                FollowRectIntoMesh(texture, colour, columnLeft, tileTop, columnRight, tileBottom, depth, u1, v1, u2, v2,
                                   static_cast<StripDirection>(1));
            }
            columnLeft += tileWidth;
            columnRight += tileWidth;
        }
    } else {
        float rowTop = top;
        float rowBottom = rowTop + tileHeight;
        for (int i = 0; i < tilesY; i++) {
            float tileLeft = left;
            float tileRight = tileLeft + tileWidth;
            InsertRectIntoMesh(texture, colour, tileLeft, rowTop, tileRight, rowBottom, depth, u1, v1, u2, v2,
                               static_cast<StripDirection>(0));
            for (int j = 1; j < tilesX; j++) {
                tileLeft += tileWidth;
                tileRight += tileWidth;
                FollowRectIntoMesh(texture, colour, tileLeft, rowTop, tileRight, rowBottom, depth, u1, v1, u2, v2,
                                   static_cast<StripDirection>(0));
            }
            rowTop += tileHeight;
            rowBottom += tileHeight;
        }
    }

    if (offsetX > 0) {
        // the left edge
        float x1 = x;
        float x2 = offsetX + static_cast<float>(x);
        float tileTop = static_cast<float>(top) + tileHeight;
        float tileBottom = TMath::Min(tileTop, static_cast<float>(y - restY + height));
        u1 = (sectionX + sectionWidth - offsetX) * (1.0f / textureWidth);
        v1 = sectionY * (1.0f / textureHeight);
        u2 = (sectionX + sectionWidth) * (1.0f / textureWidth);
        v2 = (sectionY + sectionHeight) * (1.0f / textureHeight);
        MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
        InsertRectIntoMesh(texture, colour, x1, top, x2, tileBottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(1));
        tileBottom += tileHeight;
        for (int row = 1; row < tilesY; row++) {
            FollowRectIntoMesh(texture, colour, x1, tileTop, x2, tileBottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(1));
            tileTop += tileHeight;
            tileBottom += tileHeight;
        }
    }
    if (restX > 0) {
        // the right edge
        float x1 = static_cast<float>(x) - restX + width;
        float x2 = static_cast<float>(x) + width;
        float tileTop = static_cast<float>(top) + tileHeight;
        float tileBottom = TMath::Min(tileTop, static_cast<float>(y) - restY + height);
        u1 = sectionX * (1.0f / textureWidth);
        v1 = sectionY * (1.0f / textureHeight);
        u2 = (sectionX + restX) * (1.0f / textureWidth);
        v2 = (sectionY + tileHeight) * (1.0f / textureHeight);
        MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
        InsertRectIntoMesh(texture, colour, x1, top, x2, tileBottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(1));
        tileBottom += tileHeight;
        for (int row = 1; row < tilesY; row++) {
            FollowRectIntoMesh(texture, colour, x1, tileTop, x2, tileBottom, depth, u1, v1, u2, v2, static_cast<StripDirection>(1));
            tileTop += tileHeight;
            tileBottom += tileHeight;
        }
    }
    if (offsetY > 0) {
        // the top edge
        float y1 = y;
        float y2 = offsetY + static_cast<float>(y);
        float tileLeft = static_cast<float>(left) + tileWidth;
        float tileRight = TMath::Min(tileLeft, static_cast<float>(x) - restX + width);
        u1 = sectionX * (1.0f / textureWidth);
        v1 = (sectionY + sectionHeight - offsetY) * (1.0f / textureHeight);
        u2 = (sectionX + sectionWidth) * (1.0f / textureWidth);
        v2 = (sectionY + sectionHeight) * (1.0f / textureHeight);
        MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
        InsertRectIntoMesh(texture, colour, left, y1, tileRight, y2, depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        tileRight += tileWidth;
        for (int column = 1; column < tilesX; column++) {
            FollowRectIntoMesh(texture, colour, tileLeft, y1, tileRight, y2, depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
            tileLeft += tileWidth;
            tileRight += tileWidth;
        }
    }
    if (restY > 0) {
        // the bottom edge
        float y1 = static_cast<float>(y) - restY + height;
        float y2 = static_cast<float>(y) + height;
        float tileLeft = static_cast<float>(left) + tileWidth;
        float tileRight = TMath::Min(tileLeft, static_cast<float>(x) - restX + width);
        u1 = sectionX * (1.0f / textureWidth);
        v1 = sectionY * (1.0f / textureHeight);
        u2 = (sectionX + sectionWidth) * (1.0f / textureWidth);
        v2 = (sectionY + restY) * (1.0f / textureHeight);
        MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
        InsertRectIntoMesh(texture, colour, left, y1, tileRight, y2, depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        tileRight += tileWidth;
        for (int column = 1; column < tilesX; column++) {
            FollowRectIntoMesh(texture, colour, tileLeft, y1, tileRight, y2, depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
            tileLeft += tileWidth;
            tileRight += tileWidth;
        }
    }
    if (offsetX > 0) {
        if (offsetY > 0) {
            u1 = (sectionX + sectionWidth - offsetX) * (1.0f / textureWidth);
            v1 = (sectionY + sectionHeight - offsetY) * (1.0f / textureHeight);
            u2 = (sectionX + sectionWidth) * (1.0f / textureWidth);
            v2 = (sectionY + sectionHeight) * (1.0f / textureHeight);
            MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
            InsertRectIntoMesh(texture, colour, x, y, offsetX + static_cast<float>(x),
                               offsetY + static_cast<float>(y), depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        }
        if (restY > 0) {
            u1 = (sectionX + sectionWidth - offsetX) * (1.0f / textureWidth);
            v1 = sectionY * (1.0f / textureHeight);
            u2 = (sectionX + sectionWidth) * (1.0f / textureWidth);
            v2 = (sectionY + restY) * (1.0f / textureHeight);
            MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
            InsertRectIntoMesh(texture, colour, x, static_cast<float>(y) - restY + height, offsetX + static_cast<float>(x),
                               height + static_cast<float>(y), depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        }
    }
    if (restX > 0) {
        if (restY > 0) {
            u1 = sectionX * (1.0f / textureWidth);
            v1 = sectionY * (1.0f / textureHeight);
            u2 = (sectionX + restX) * (1.0f / textureWidth);
            v2 = (sectionY + restY) * (1.0f / textureHeight);
            MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
            InsertRectIntoMesh(texture, colour, static_cast<float>(x) - restX + width, static_cast<float>(y) - restY + height,
                               width + static_cast<float>(x), height + static_cast<float>(y), depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        }
        if (offsetY > 0) {
            u1 = sectionX * (1.0f / textureWidth);
            v1 = (sectionY + sectionHeight - offsetY) * (1.0f / textureHeight);
            u2 = (sectionX + restX) * (1.0f / textureWidth);
            v2 = (sectionY + sectionHeight) * (1.0f / textureHeight);
            MirrorUV(u1, v1, u2, v2, section->GetMirrorX(), section->GetMirrorY());
            InsertRectIntoMesh(texture, colour, static_cast<float>(x) - restX + width, y, width + static_cast<float>(x),
                               offsetY + static_cast<float>(y), depth, u1, v1, u2, v2, static_cast<StripDirection>(0));
        }
    }
}

PGUITRDisplayContext::PGUITRDisplayContext()
    : m_pTextureFactory(0),
      m_pFontFactory(0),
      m_pShader(0),
      m_pRootResource(0),
      m_fScaleX(1.0f),
      m_fScaleY(1.0f),
      m_unkAB8(0)
{
}

PGUITRDisplayContext::~PGUITRDisplayContext()
{
    if (m_pTextureFactory)
    {
        delete m_pTextureFactory;
    }
    if (m_pFontFactory)
    {
        delete m_pFontFactory;
    }
}

void PGUITRDisplayContext::Create(Toshi::TManagedPtr<Toshi::TRenderInterface> renderer)
{
    m_pTextureFactory = new PGUITRTextureFactory;
    m_pFontFactory = new PGUITRFontFactory;
    m_pRenderInterface = renderer;
    Create();
}

void PGUITRDisplayContext::Create(Toshi::TManagedPtr<Toshi::TRenderInterface> renderer, PGUITRTextureFactory* textureFactory,
                                  PGUITRFontFactory* fontFactory)
{
    m_pTextureFactory = textureFactory;
    m_pFontFactory = fontFactory;
    m_pRenderInterface = renderer;
    Create();
}

void PGUITRDisplayContext::PopTransform()
{
    m_oTransforms.Pop();
    m_pShader->SetTransform(m_oTransforms.Top());
}

void PGUITRDisplayContext::EndScene()
{
    m_pShader->EndMeshGeneration();
    m_pRenderInterface->FlushShaders();
}

// Only strings that change from frame to frame are wrapped by the caller; the others are drawn as they are
void PGUITRDisplayContext::DrawLabel(const Toshi::TGUIRectangle* rect, const Toshi::TGUIFont* font, const Toshi::TGUIColour& colour,
                                     const Toshi::TLString& text)
{
    DrawLabel(rect, font, colour, *text, text.IsTemporary());
}

void PGUITRDisplayContext::BeginScene()
{
    Toshi::TRenderContext* context = m_pRenderInterface->GetCurrentRenderContext();
    Toshi::TRenderContext::PROJECTIONPARAMS params;
    params.m_Centre.x = 0.0f;
    params.m_Centre.y = 0.0f;
    params.m_Proj.x = m_fScaleX;
    params.m_Proj.y = m_fScaleY;
    params.m_fNearClip = -6553.5f;
    params.m_fFarClip = 0.0f;
    context->SetProjType(Toshi::TRenderContext::PROJTYPE_ORTHOGRAPHIC);
    context->SetProjectionParameters(params);
    context->Update();
    context->SetModelViewMatrix(Toshi::TMatrix44::IDENTITY);
    m_oTransforms.Top() = Toshi::TMatrix44::IDENTITY;
    m_oModulateColours.Top() = Toshi::TGUIColour(static_cast<unsigned char>(0xFF), static_cast<unsigned char>(0xFF), static_cast<unsigned char>(0xFF),
                                                                   static_cast<unsigned char>(0xFF));
    m_oAdditiveColours.Top() = Toshi::TGUIColour(static_cast<unsigned char>(0), static_cast<unsigned char>(0), static_cast<unsigned char>(0),
                                                                     static_cast<unsigned char>(0));
    m_pShader->SetMaterial(0);
    m_pShader->BeginMeshGeneration();
    m_unkAB8 = -15;
}

// The transforms after the last place of the stack are not kept
void PGUITRDisplayContext::PushScale(float scaleX, float scaleY)
{
    Toshi::TMatrix44 transform = m_oTransforms.Top();
    transform.Scale(scaleX, scaleY, 1.0f);
    m_oTransforms.Push(transform);
    m_pShader->SetTransform(m_oTransforms.Top());
}

// The centre is relative to the current clip rectangle
void PGUITRDisplayContext::PushRotation(float angle, int centreX, int centreY)
{
    Toshi::TMatrix44 transform = m_oTransforms.Top();
    const Toshi::TGUIRectangle& clip = GetCurrentClip();
    centreX += clip.GetX();
    centreY += clip.GetY();
    transform.Translate(static_cast<float>(centreX), static_cast<float>(centreY), 0.0f);
    transform.RotateZ(angle);
    transform.Translate(static_cast<float>(-centreX), static_cast<float>(-centreY), 0.0f);
    m_oTransforms.Push(transform);
    m_pShader->SetTransform(m_oTransforms.Top());
}
