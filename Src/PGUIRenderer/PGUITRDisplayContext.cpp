// GUI display context: class functions and accessors.
#include "PGUIRenderer.h"
#include "TNewDelete.h"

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
    return m_pRenderInterface;
}

void PGUITRDisplayContext::SetScaleY(float scale)
{
    m_fScaleY = scale;
}

void PGUITRDisplayContext::SetScaleX(float scale)
{
    m_fScaleX = scale;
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
