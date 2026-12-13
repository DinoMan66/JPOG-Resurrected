// GUI render object and viewport handler: class functions and accessors.
#include "PGUIRenderer.h"
#include "TNewDelete.h"

using Toshi::TClass;
using Toshi::TObject;
using Toshi::TPCString;

void __stdcall PGUITRRenderObject::DeinitialiseStatic()
{
}

void __stdcall PGUITRRenderObject::InitialiseStatic()
{
}

TObject* __stdcall PGUITRRenderObject::CreateObjectInPlace(void* p)
{
    return new (p) PGUITRRenderObject;
}

TObject* __stdcall PGUITRRenderObject::CreateObject()
{
    return new PGUITRRenderObject;
}

TClass& PGUITRRenderObject::GetClass() const
{
    return m_sClass;
}

Toshi::TGUIScreen* PGUITRRenderObject::GetScreen()
{
    return m_pScreen;
}

Toshi::TViewport* PGUITRRenderObject::GetViewport() const
{
    return m_pViewport;
}

void PGUITRRenderObject::OnDestroy()
{
}

bool PGUITRRenderObject::Create(int renderOrder)
{
    m_iRenderOrder = renderOrder;
    return Toshi::TResource::Create();
}

int PGUITRRenderObject::GetRenderOrder() const
{
    return m_iRenderOrder;
}

bool __stdcall PGUITRViewportHandler::OnUpdateEvent(PGUITRViewportHandler*, Toshi::TViewport*, Toshi::TUpdateEvent*)
{
    return true;
}

PGUITRRenderObject& PGUITRViewportHandler::GetRenderObject()
{
    return *m_pRenderObject;
}
