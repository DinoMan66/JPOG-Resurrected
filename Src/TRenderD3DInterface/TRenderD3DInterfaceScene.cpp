// TRenderD3DInterface: the end of a scene and the gamma ramp's capability (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TMSWindow.h"

namespace Toshi {

static const HRESULT D3DERR_DEVICELOST = 0x88760868;
static const HRESULT D3DERR_DEVICENOTRESET = 0x88760869;

// The whole window is drawn
bool TRenderD3DInterface::BeginScene()
{
    if (TRenderInterface::BeginScene() == true) {
        if (m_pD3DDevice->BeginScene() < 0) {
            return false;
        }
        RECT rect;
        GetWindowRect(GetMSWindow()->GetHWND(), &rect);
        D3DVIEWPORT8 viewport;
        viewport.X = 0;
        viewport.Y = 0;
        viewport.Width = rect.right - rect.left;
        viewport.Height = rect.bottom - rect.top;
        viewport.MinZ = 0.0f;
        viewport.MaxZ = 1.0f;
        m_pD3DDevice->SetViewport(&viewport);
        IDirect3DSurface8* surface;
        m_pD3DDevice->GetRenderTarget(&surface);
        if (surface != 0) {
            D3DSURFACE_DESC desc;
            surface->GetDesc(&desc);
            surface->Release();
        }
        UpdateColourSettings();
        m_bInScene = true;
        BeginSceneEvent event;
        m_BeginSceneEmitter.Throw(&event);
    }
    return true;
}

bool TRenderD3DInterface::EndScene()
{
    if (IsInScene() == true) {
        EndSceneEvent event;
        m_EndSceneEmitter.Throw(&event);
        if (m_pD3DDevice->EndScene() < 0) {
            return false;
        }
        if (m_pD3DDevice->Present(0, 0, 0, 0) == D3DERR_DEVICELOST) {
            HRESULT result = m_pD3DDevice->TestCooperativeLevel();
            if (result != 0) {
                switch (result) {
                case D3DERR_DEVICELOST:
                    LostDevice();
                    break;
                case D3DERR_DEVICENOTRESET:
                    ResetDevice();
                    break;
                }
            }
        }
        m_bInScene = false;
    }
    TRenderInterface::EndScene();
    return true;
}

// The device is only asked once: whether it can show a full screen gamma ramp
bool TRenderD3DInterface::IsCapableColourCorrection()
{
    if (m_unk219) {
        return m_unk21A;
    }
    m_unk21A = false;
    D3DCAPS8 caps;
    if (m_pD3DDevice->GetDeviceCaps(&caps) < 0) {
        return m_unk21A;
    }
    if (caps.Caps2 & 0x20000) {
        m_unk21A = true;
        return true;
    }
    return m_unk21A;
}

} // namespace Toshi
