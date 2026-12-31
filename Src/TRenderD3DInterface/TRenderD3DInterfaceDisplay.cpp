// TRenderD3DInterface::CreateDisplay: the Direct3D device for the wanted display mode, its window, the text on the screen
// and the texture that stands in for a missing one. Apart from the members it calls out of line (TU-split rule).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include <string.h>
#include "TRenderD3DInterface.h"
#include "TDebugText.h"
#include "TTextureFactory.h"

namespace Toshi {

// The renderer's text on the screen; not exported, so only what is called here is declared
class TDebugTextD3D : public TDebugText
{
public:
    static TDebugTextD3D* __stdcall Create(TRenderInterface* renderer, int bufferSize);     // name: guess (0x4c80)
};

static const int MAX_DESKTOP_WIDTH = 2000;                              // wider: two monitors side by side

bool TRenderD3DInterface::CreateDisplay(const DisplayParams* params)
{
    if (!TRenderInterface::CreateDisplay(params))
    {
        FailedDisplayMessageBox();
        return false;
    }
    m_pCurrentDevice = static_cast<TD3DAdapter::Mode::Device*>(const_cast<TRenderAdapter::Mode::Device*>(FindDevice(params)));
    m_oDisplayParams = *params;
    if (m_pCurrentDevice)
    {
        RECT desktop;
        GetClientRect(GetDesktopWindow(), &desktop);
        if (desktop.right > MAX_DESKTOP_WIDTH)
            desktop.right /= 2;

        // A window goes to the middle of the desktop
        int x;
        int y;
        if (GetCurrentDisplayParams()->bWindowed == true)
        {
            x = (desktop.right - GetCurrentDevice()->GetMode()->GetWidth()) / 2;
            y = (desktop.bottom - GetCurrentDevice()->GetMode()->GetHeight()) / 2;
        }
        else
        {
            x = 0;
            y = 0;
        }

        memset(&m_oPresentParams, 0, sizeof(m_oPresentParams));
        m_oPresentParams.Windowed = GetCurrentDisplayParams()->bWindowed;
        m_oPresentParams.BackBufferCount = 1;
        m_oPresentParams.MultiSampleType = D3DMULTISAMPLE_NONE;
        m_oPresentParams.SwapEffect = D3DSWAPEFFECT_DISCARD;
        m_oPresentParams.EnableAutoDepthStencil = TRUE;
        m_oPresentParams.AutoDepthStencilFormat = GetD3DDepthStencilFormat(
            static_cast<TRenderAdapter::Mode::Device::DEPTHSTENCILFORMAT>(GetCurrentDisplayParams()->eDepthStencilFormat));
        m_oPresentParams.hDeviceWindow = GetMSWindow()->GetHWND();
        m_oPresentParams.BackBufferWidth = GetCurrentDisplayParams()->iWidth;
        m_oPresentParams.BackBufferHeight = GetCurrentDisplayParams()->iHeight;

        TD3DAdapter::Mode* mode = static_cast<TD3DAdapter::Mode*>(GetCurrentDevice()->GetMode());
        TD3DAdapter* adapter = static_cast<TD3DAdapter*>(mode->GetAdapter());
        if (GetCurrentDisplayParams()->bWindowed == true)
            m_oPresentParams.BackBufferFormat = static_cast<_D3DFORMAT>(adapter->GetDesktopMode()->GetD3DDisplayMode()->Format);
        else
            m_oPresentParams.BackBufferFormat = mode->GetBackBufferFormat(GetCurrentDisplayParams()->uiColourDepth);

        HRESULT result = m_pD3D->CreateDevice(adapter->GetAdapterIndex(),
                                              adapter->GetD3DDeviceType(GetCurrentDevice()->GetDeviceIndex()),
                                              GetMSWindow()->GetHWND(),
                                              GetCurrentDevice()->GetD3DBehaviorFlags(),
                                              &m_oPresentParams, &m_pD3DDevice);
        if (FAILED(result))
        {
            FailedD3DMessageBox();
            TD3DAssert(result, "Failed to create D3D Device!");
            return false;
        }
        SetDefaultRenderStates();
        if (GetCurrentDisplayParams()->bWindowed == true)
            GetMSWindow()->SetWindowed();
        else
            GetMSWindow()->SetFullscreen();
        GetMSWindow()->Position(x, y, GetCurrentDisplayParams()->iWidth, GetCurrentDisplayParams()->iHeight);
        GetMSWindow()->Enable();

        IDirect3DSurface8* backBuffer;
        m_pD3DDevice->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
        backBuffer->GetDesc(&m_oBackBufferDesc);
        backBuffer->Release();
        m_pD3DDevice->ShowCursor(TRUE);

        m_pDebugText = TDebugTextD3D::Create(this, 0);

        unsigned int texels[128];
        for (int i = 0; i < 128; i++)
        {
            texels[i] = 0;
        }
        TTextureFactory* factory = static_cast<TTextureFactory*>(GetSystemResource(static_cast<SYSRESOURCES>(18)));
        m_pInvalidTexture = factory->CreateTextureFromMemory(texels, 256, 17, 8, 8);

        EnableColourCorrection(true);
        m_bDisplayCreated = true;
        return true;
    }
    FailedDisplayMessageBox();
    return false;
}

} // namespace Toshi
