// TMSWindow: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TMSWindow.h"
#include "TRenderD3DInterface.h"
#include "TCString.h"

namespace Toshi {

LRESULT CALLBACK f100055a0(HWND window, UINT message, WPARAM wParam, LPARAM lParam);          // the window procedure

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

// An empty window that covers nothing yet; CreateDisplay gives it its size
bool TMSWindow::Create(TRenderD3DInterface* renderer, const char* title)
{
    m_hInstance = GetModuleHandleA(0);
    Destroy();
    m_pRenderer = renderer;
    HICON icon = LoadIconA(0, IDI_APPLICATION);
    TCString className(TRenderD3DInterface::m_sClass.GetName());
    WNDCLASSA windowClass = { 0, f100055a0, 0, 0, 0, 0, 0, 0, 0, 0 };
    windowClass.hInstance = m_hInstance;
    windowClass.hIcon = icon;
    windowClass.lpszClassName = className;
    RegisterClassA(&windowClass);
    m_hWnd = CreateWindowExA(0, TRenderD3DInterface::m_sClass.GetName(), title, WS_POPUP | WS_VISIBLE, 0, 0, 0, 0, 0, 0, m_hInstance, this);
    if (!m_hWnd)
    {
        return false;
    }
    Disable();
    return true;
}

} // namespace Toshi
