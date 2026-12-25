// GUI display context: class functions and accessors.
#include "PGUIRenderer.h"
#include "TNewDelete.h"
#include "TSpriteShader.h"
#include "TLString.h"

using Toshi::TClass;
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

PGUITRDisplayContext::PGUITRDisplayContext()
    : m_pTextureFactory(0),
      m_pFontFactory(0),
      m_pShader(0),
      m_pRootResource(0),
      m_fScaleX(1.0f),
      m_fScaleY(1.0f),
      m_iTransformDepth(0),
      m_iModulateColourDepth(0),
      m_iAdditiveColourDepth(0),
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
    m_iTransformDepth--;
    if (m_iTransformDepth < 0) {
        m_iTransformDepth = 0;
    }
    m_pShader->SetTransform(m_aTransforms[m_iTransformDepth]);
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
