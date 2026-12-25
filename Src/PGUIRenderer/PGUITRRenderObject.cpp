// GUI render object and viewport handler: class functions and accessors.
#include "PGUIRenderer.h"
#include "TNewDelete.h"
#include "TGUIScreen.h"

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

PGUITRRenderObject::PGUITRRenderObject()
    : m_oViewportHandler(*this), m_pViewport(0), m_pScreen(0), m_iRenderOrder(0)
{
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

PGUITRViewportHandler::PGUITRViewportHandler(PGUITRRenderObject& renderObject)
    : m_pRenderObject(&renderObject)
{
}

void PGUITRViewportHandler::ConnectEventHandlers()
{
    if (m_pRenderObject->GetViewport())
    {
        m_oUpdateListener.Connect(&m_pRenderObject->GetViewport()->GetUpdateEmitter(), this, OnUpdateEvent, 0);
        m_oBeginRenderListener.Connect(&m_pRenderObject->GetViewport()->GetBeginRenderEmitter(), this,
                                       OnBeginRenderEvent, 0);
        m_oRenderListener.Connect(&m_pRenderObject->GetViewport()->GetRenderEmitter(), this, OnRenderEvent, 0);
        m_oEndRenderListener.Connect(&m_pRenderObject->GetViewport()->GetEndRenderEmitter(), this,
                                     OnEndRenderEvent, 0);
    }
}

void PGUITRViewportHandler::DisconnectEventHandlers()
{
    m_oUpdateListener.Disconnect();
    m_oBeginRenderListener.Disconnect();
    m_oRenderListener.Disconnect();
    m_oEndRenderListener.Disconnect();
}

bool __stdcall PGUITRViewportHandler::OnUpdateEvent(PGUITRViewportHandler*, Toshi::TViewport*,
                                                    Toshi::TViewport::UpdateEvent*)
{
    return true;
}

Toshi::TViewport* PGUITRViewportHandler::GetViewport()
{
    return m_pRenderObject->GetViewport();
}

PGUITRRenderObject& PGUITRViewportHandler::GetRenderObject()
{
    return *m_pRenderObject;
}

PGUITRRenderObject::~PGUITRRenderObject()
{
}

bool __stdcall PGUITRViewportHandler::OnBeginRenderEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport,
                                                         Toshi::TViewport::BeginRenderEvent* event)
{
    Toshi::TGUIScreen* screen = handler->m_pRenderObject->GetScreen();
    if (screen != 0)
    {
        screen->GetDisplayContext()->BeginScene();
    }
    return true;
}

bool __stdcall PGUITRViewportHandler::OnEndRenderEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport,
                                                       Toshi::TViewport::EndRenderEvent* event)
{
    Toshi::TGUIScreen* screen = handler->m_pRenderObject->GetScreen();
    if (screen != 0)
    {
        screen->GetDisplayContext()->EndScene();
    }
    return true;
}
