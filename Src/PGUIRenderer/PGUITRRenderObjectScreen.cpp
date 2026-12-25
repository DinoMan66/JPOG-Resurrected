// PGUITRRenderObject: the screen it draws and the viewport it draws to.
#include "PGUIRenderer.h"
#include "TGUIScreen.h"

// Returns the new viewport. The screen is scaled to it
Toshi::TViewport* PGUITRRenderObject::SetViewport(Toshi::TViewport* viewport)
{
    if (m_pViewport != 0) {
        m_oViewportHandler.DisconnectEventHandlers();
    }
    m_pViewport = viewport;
    if (viewport != 0) {
        m_oViewportHandler.ConnectEventHandlers();
        if (m_pScreen != 0) {
            PGUITRDisplayContext* context = static_cast<PGUITRDisplayContext*>(m_pScreen->GetDisplayContext());
            context->SetScaleX(m_pViewport->GetWidth() / m_pScreen->GetWidth());
            context->SetScaleY(m_pViewport->GetHeight() / m_pScreen->GetHeight());
        }
    }
    return m_pViewport;
}

// Returns the screen it had before
Toshi::TGUIScreen* PGUITRRenderObject::SetScreen(Toshi::TGUIScreen* screen)
{
    Toshi::TGUIScreen* previous = m_pScreen;
    m_pScreen = screen;
    if (m_pViewport != 0 && screen != 0) {
        PGUITRDisplayContext* context = static_cast<PGUITRDisplayContext*>(screen->GetDisplayContext());
        context->SetScaleX(m_pViewport->GetWidth() / m_pScreen->GetWidth());
        context->SetScaleY(m_pViewport->GetHeight() / m_pScreen->GetHeight());
    }
    return previous;
}
