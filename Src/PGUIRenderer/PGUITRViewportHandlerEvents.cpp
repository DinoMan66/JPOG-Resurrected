// PGUITRViewportHandler::OnRenderEvent, which calls PGUITRRenderObject::GetScreen out of line (TU-split rule, MATCHING_NOTES).
#include "PGUIRenderer.h"
#include "TGUIScreen.h"

// The first render object of a screen paints all of it, the ones after it go on with a painting that was interrupted
bool PGUITRViewportHandler::OnRenderEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event)
{
    PGUITRRenderObject* renderObject = handler->m_pRenderObject;
    Toshi::TGUIScreen* screen = renderObject->GetScreen();
    if (screen != 0) {
        if (renderObject->GetRenderOrder() == 0) {
            screen->Paint(0);
        } else if (screen->GetPaintWidget() != 0) {
            screen->Paint(screen->GetPaintWidget());
        }
    }
    return true;
}
