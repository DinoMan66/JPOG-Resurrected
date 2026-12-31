// Toshi::TRenderCaptureD3D.
// Source: Z:\Toshi\Source\TRenderD3D\TRenderCaptureD3D.cpp (recorded in the binary).
#define TRENDERD3DINTERFACE_EXPORTS
#include <string.h>
#include "TNewDelete.h"
#include "TRenderCaptureD3D.h"
#include "TMemory.h"
#include "TRenderD3DInterface.h"
#include "TRenderInterface.h"
#include "TD3DAdapter.h"
#include "TMSWindow.h"
#include "D3DLockedRect.h"

namespace Toshi {

TRenderCaptureD3D::TRenderCaptureD3D()
{
    m_unk14 = 0;
    m_unk18 = false;
    m_pBuffer = 0;
}

TRenderCaptureD3D::~TRenderCaptureD3D()
{
    ReleaseBuffer();
}

bool TRenderCaptureD3D::Create(FORMAT format, int width, int height)
{
    m_eFormat = format;
    m_iWidth = width;
    m_iHeight = height;
    return true;
}

void TRenderCaptureD3D::Destroy()
{
    ReleaseBuffer();
}

// Copies the front buffer into a new buffer of m_iWidth by m_iHeight pixels, sampled evenly, with red and blue
// swapped. In a window the frame (10 pixels at the sides and bottom, 25 at the top) is left out.
bool TRenderCaptureD3D::Request()
{
    ReleaseBuffer();
    TRenderD3DInterface* renderer = (TRenderD3DInterface*)TRenderInterface::GetRenderer();
    IDirect3DDevice8* device = renderer->GetD3DDevice();
    TRenderAdapter::Mode* mode = renderer->GetCurrentDevice()->GetMode();
    TD3DAdapter* adapter = (TD3DAdapter*)mode->GetAdapter();
    IDirect3DSurface8* surface;
    if (device->CreateImageSurface(adapter->GetDesktopMode()->GetD3DDisplayMode()->Width,
                                   adapter->GetDesktopMode()->GetD3DDisplayMode()->Height,
                                   D3DFMT_A8R8G8B8, &surface) < 0) {
        return false;
    }
    if (device->GetFrontBuffer(surface) < 0) {
        return false;
    }

    RECT rect;
    GetWindowRect(renderer->GetMSWindow()->GetHWND(), &rect);
    if (renderer->GetCurrentDisplayParams()->bWindowed == true) {
        rect.left = (int)(rect.left + 10.0f);
        rect.top = (int)(rect.top + 25.0f);
        rect.right = (int)(rect.right - 10.0f);
        rect.bottom = (int)(rect.bottom - 10.0f);
    }
    else {
        rect.left = 0;
        rect.top = 0;
        rect.right = mode->GetWidth();
        rect.bottom = mode->GetHeight();
    }

    D3DLOCKED_RECT locked;
    if (surface->LockRect(&locked, 0, D3DLOCK_READONLY) < 0) {
        surface->Release();
        return false;
    }
    m_pBuffer = tmalloc(m_iWidth * 4 * m_iHeight, 0, -1);
    memset(m_pBuffer, 0xFF, m_iWidth * 4 * m_iHeight);

    unsigned char* dest = (unsigned char*)m_pBuffer;
    unsigned int stepX = (unsigned int)(rect.right - rect.left) / m_iWidth;
    unsigned int stepY = (unsigned int)(rect.bottom - rect.top) / m_iHeight;
    for (unsigned int y = 0; y < (unsigned int)m_iHeight; y++) {
        unsigned char* source = (unsigned char*)locked.pBits + (rect.top * locked.Pitch + rect.left * 4) + locked.Pitch * stepY * y;
        for (unsigned int x = 0; x < (unsigned int)m_iWidth; x++) {
            dest[0] = source[2];
            dest[1] = source[1];
            dest[2] = source[0];
            source += stepX * 4;
            dest += 4;
        }
    }
    surface->UnlockRect();
    surface->Release();
    return true;
}

bool TRenderCaptureD3D::Wait()
{
    return true;
}

bool TRenderCaptureD3D::Poll()
{
    return m_pBuffer != 0;
}

void* TRenderCaptureD3D::ObtainBuffer()
{
    return m_pBuffer;
}

void TRenderCaptureD3D::ReleaseBuffer()
{
    if (m_pBuffer != 0)
    {
        tfree(m_pBuffer);
        m_pBuffer = 0;
    }
}

} // namespace Toshi
