// TMSWindow: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TMSWindow.h"
#include "TRenderD3DInterface.h"
#include "TCString.h"

namespace Toshi {

void TMSWindow::Destroy()                                           // 0x5990
{
    if (GetHWND() != 0)
    {
        Disable();
        DestroyWindow(GetHWND());
        m_hWnd = 0;
    }
    if (m_pRenderer != 0)
    {
        TCString className(TRenderD3DInterface::m_sClass.GetName());
        UnregisterClassA(className, m_hInstance);
        m_pRenderer = 0;
    }
}

} // namespace Toshi
