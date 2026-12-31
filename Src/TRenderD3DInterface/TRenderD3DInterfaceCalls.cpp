// TRenderD3DInterface: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderD3DInterface.h"
#include "TRenderCaptureD3D.h"
#include "TRenderContextD3D.h"
#include "TModelD3D.h"
#include "TTextureResource.h"
#include "TDebugText.h"
#include "TMath.h"

namespace Toshi {

void TRenderD3DInterface::CreateAcceleratorTable()
{
    DestroyAcceleratorTable();
    ACCEL accelerators[2];
    accelerators[0].fVirt = FVIRTKEY;
    accelerators[0].key = VK_ESCAPE;
    accelerators[0].cmd = 0;
    accelerators[1].fVirt = FALT;
    accelerators[1].key = VK_RETURN;
    accelerators[1].cmd = 1;
    m_hAccelTable = ::CreateAcceleratorTable(accelerators, 2);
}

// A gamma of 0.5 changes nothing; below and above it the exponent moves towards that of the lowest and the highest gamma
float TRenderD3DInterface::TransformGamma(float gamma, float value)
{
    if (gamma > 0.5f)
    {
        float t = (gamma - 0.5f) * 2.0f;
        return TMath::Pow(value, 1.0f / (1.0f - t + t * scm_fGammaMax));
    }
    if (gamma < 0.5f)
    {
        float t = -((gamma - 0.5f) * 2.0f);
        return TMath::Pow(value, 1.0f / (1.0f - t + t * scm_fGammaMin));
    }
    return value;
}

// The whole target is cleared, whatever rectangle is given
void TRenderD3DInterface::Clear(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int flags,
                                unsigned char red, unsigned char green, unsigned char blue, float depth, unsigned int stencil)
{
    DWORD clearFlags = 0;
    if (flags & 1)
        clearFlags |= D3DCLEAR_TARGET;
    if (flags & 2)
    {
        clearFlags |= D3DCLEAR_ZBUFFER;
        depth = TMath::Max(depth, 0.0f);
        depth = TMath::Min(depth, 1.0f);
    }
    if (flags & 4)
        clearFlags |= D3DCLEAR_STENCIL;
    m_pD3DDevice->Clear(0, 0, clearFlags, D3DCOLOR_XRGB(red, green, blue), depth, stencil);
}

bool TRenderD3DInterface::Destroy()
{
    if (!IsCreated())
        return true;
    TWString(L"Destroying TRenderD3DInterface\n").Print();
    FlushDyingResources();
    DestroyShaders();
    FlushDyingResources();
    DestroySystemResources();
    UnloadShaders();
    DestroyDisplay();
    GetMSWindow()->Destroy();
    DestroyAcceleratorTable();
    SAFE_RELEASE_CLEAR(m_pD3D);
    TWString(L"Destroyed TRenderD3DInterface\n").Print();
    return TRenderInterface::Destroy();
}

} // namespace Toshi
