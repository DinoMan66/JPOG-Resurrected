// TMSWindow: the constructor.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TRenderD3DInterface.h"
#include "TCString.h"

namespace Toshi {

TMSWindow::TMSWindow()
    : m_hWnd(0), m_pRenderer(0), m_bEnabled(false), m_bWindowed(true)
{
    TCString name(TRenderD3DInterface::m_sClass.GetName());
    Destroy();
}

} // namespace Toshi
