// TRenderD3DInterface: the end of a scene and the gamma ramp's capability (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"

namespace Toshi {

static const HRESULT D3DERR_DEVICELOST = 0x88760868;
static const HRESULT D3DERR_DEVICENOTRESET = 0x88760869;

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
                if (result == D3DERR_DEVICELOST) {
                    LostDevice();
                } else if (result == D3DERR_DEVICENOTRESET) {
                    ResetDevice();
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
    if (m_pD3DDevice->GetDeviceCaps(&caps) >= 0) {
        if (caps.Caps2 & 0x20000) {
            m_unk21A = true;
            return true;
        }
    }
    return m_unk21A;
}

} // namespace Toshi
