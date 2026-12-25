// ARenderer: tells the listeners that rendering starts.
#include "ARenderer.h"

void ARenderer::ThrowPreRenderEvents()
{
    PreRenderEvent event;
    m_oPreRenderEmitter.Throw(event);
}
