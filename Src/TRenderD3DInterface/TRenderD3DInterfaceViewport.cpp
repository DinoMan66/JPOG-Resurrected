// TRenderD3DInterface::ConnectDefaultViewportHandlers: every viewport gets a handler that listens to the start and the
// end of its rendering.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TViewport.h"

namespace Toshi {

// The handler class is not exported; its two callbacks are local functions of this DLL (0x100047f0, 0x10004a40) that
// are not written yet.  names: guess
class TD3DViewportHandler : public TViewport::THandler
{
public:
    TD3DViewportHandler(TViewport& viewport);

    static bool __stdcall OnBeginRender(TD3DViewportHandler* handler, TViewport* viewport, TViewport::BeginRenderEvent* event);
    static bool __stdcall OnEndRender(TD3DViewportHandler* handler, TViewport* viewport, TViewport::EndRenderEvent* event);

    /* 0x14 */ TListener<TD3DViewportHandler, TViewport, TViewport::BeginRenderEvent> m_oBeginRenderListener;
    /* 0x28 */ TListener<TD3DViewportHandler, TViewport, TViewport::EndRenderEvent> m_oEndRenderListener;
};

TD3DViewportHandler::TD3DViewportHandler(TViewport& viewport)
    : TViewport::THandler(viewport)
{
}

void TRenderD3DInterface::ConnectDefaultViewportHandlers(TViewport& viewport)
{
    TRenderInterface::ConnectDefaultViewportHandlers(viewport);
    TD3DViewportHandler* handler = new TD3DViewportHandler(viewport);
    handler->m_oBeginRenderListener.Connect(&viewport.GetBeginRenderEmitter(), handler, TD3DViewportHandler::OnBeginRender, 0);
    handler->m_oEndRenderListener.Connect(&viewport.GetEndRenderEmitter(), handler, TD3DViewportHandler::OnEndRender, 0);
}

} // namespace Toshi
