// TTextureResourceHAL: the Direct3D texture itself. Apart from CreateFromFormat and Create, which call these out of line.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTextureResourceHAL.h"
#include "TRenderD3DInterface.h"
#include "TMemory.h"
#include "TSystem.h"
#include "D3DLockedRect.h"

// The D3DX functions of the DirectX 8.1 SDK
extern "C" HRESULT __stdcall D3DXCreateTextureFromFileExA(IDirect3DDevice8* device, const char* fileName, UINT width, UINT height, UINT mipLevels,
                                                          DWORD usage, int format, int pool, DWORD filter, DWORD mipFilter, DWORD colourKey,
                                                          void* imageInfo, void* palette, IDirect3DTexture8** texture);
extern "C" HRESULT __stdcall D3DXCreateTextureFromFileInMemoryEx(IDirect3DDevice8* device, const void* data, UINT dataSize, UINT width, UINT height,
                                                                 UINT mipLevels, DWORD usage, int format, int pool, DWORD filter, DWORD mipFilter,
                                                                 DWORD colourKey, void* imageInfo, void* palette, IDirect3DTexture8** texture);
extern "C" HRESULT __stdcall D3DXFilterTexture(IDirect3DTexture8* texture, const void* palette, UINT sourceLevel, DWORD filter);

namespace Toshi {

static const UINT D3DX_DEFAULT_SIZE = 0xFFFFFFFF;       // D3DX_DEFAULT
static const DWORD D3DX_FILTER_BOX_LEVELS = 5;          // D3DX_FILTER_BOX

// Makes the texture again from the memory or the file that it came from
bool TTextureResourceHAL::Validate()
{
    if (IsValid() == true)
    {
        return true;
    }
    TMemory::HALMemInfo before;
    TMemory::GetHALMemInfo(before);
    TMemory::DebugPrintHALMemInfo("ENTER TTextureResourceHAL::Validate()");
    if (m_bUnk40 == true)
    {
        if (m_pData && m_uiDataSize > 0)
        {
            if (m_uiCreateFlags & 0x40)
            {
                if (!CreateFromFormat())
                {
                    return false;
                }
            }
            else
            {
                switch (m_uiCreateFlags & 0x38)
                {
                case 8:
                    CreateFromMemory5551(m_unk4C, m_unk50, 0, m_pData);
                    break;
                case 0x10:
                    CreateFromMemory4444(m_unk4C, m_unk50, 0, m_pData);
                    break;
                case 0x20:
                    CreateFromMemory8888(m_unk4C, m_unk50, 0, m_pData);
                    break;
                default:
                    HRESULT result = D3DXCreateTextureFromFileInMemoryEx(static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice(), m_pData, m_uiDataSize, D3DX_DEFAULT_SIZE,
                                                                         D3DX_DEFAULT_SIZE, D3DX_DEFAULT_SIZE, 0, 0, 1, D3DX_FILTER_BOX_LEVELS,
                                                                         D3DX_FILTER_BOX_LEVELS, 0, &m_iWidth, 0, &m_pD3DTexture);
                    TRenderD3DInterface::TD3DAssert(result, 0);
                    break;
                }
            }
        }
    }
    else if (m_pNameEntry && !IsPPM(m_pNameEntry->m_szName))
    {
        HRESULT result = D3DXCreateTextureFromFileExA(static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice(), m_pNameEntry->m_szName, D3DX_DEFAULT_SIZE, D3DX_DEFAULT_SIZE,
                                                      D3DX_DEFAULT_SIZE, 0, 0, 1, D3DX_FILTER_BOX_LEVELS, D3DX_FILTER_BOX_LEVELS, 0, &m_iWidth, 0,
                                                      &m_pD3DTexture);
        TRenderD3DInterface::TD3DAssert(result, 0);
    }
    TMemory::HALMemInfo after;
    TMemory::GetHALMemInfo(after);
    TTextureFactory::s_iHALMemoryUsage += after.m_iUnk28;
    TMemory::DebugPrintHALMemInfo("EXIT TTextureResourceHAL::Validate()");
    return TTextureResource::Validate();
}

// 5 bits a colour and 1 bit alpha; red and blue change places
bool TTextureResourceHAL::CreateFromMemory5551(unsigned int width, unsigned int height, unsigned int mipLevels, void* data)
{
    unsigned short* source = static_cast<unsigned short*>(data);
    HRESULT result = static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice()->CreateTexture(width, height, mipLevels, 0, D3DFMT_A1R5G5B5, 1, &m_pD3DTexture);
    TRenderD3DInterface::TD3DAssert(result, 0);
    if (result >= 0)
    {
        D3DLOCKED_RECT lockedRect;
        m_pD3DTexture->LockRect(0, &lockedRect, 0, D3DLOCK_NOSYSLOCK | 0x8000);
        TRenderD3DInterface::TD3DAssert(result, 0);
        unsigned short* target = static_cast<unsigned short*>(lockedRect.pBits);
        for (unsigned int y = 0; y < height; y++)
        {
            for (unsigned int x = 0; x < width; x++)
            {
                unsigned int pixel = *source++;
                unsigned int red = pixel & 0x1F;
                unsigned int green = pixel & 0x3E0;
                unsigned int blue = (pixel >> 10) & 0x1F;
                unsigned int alpha = pixel & 0x8000;
                *target++ = blue | green | (red << 10) | alpha;
            }
        }
        m_pD3DTexture->UnlockRect(0);
        if (mipLevels == 0)
        {
            D3DXFilterTexture(m_pD3DTexture, 0, 0, D3DX_DEFAULT_SIZE);
            TSystem::MemSet(&m_iWidth, 0, 0x14);
            m_iWidth = width;
            m_iHeight = height;
        }
    }
    return true;
}

// 4 bits a colour and 4 bits alpha; red and blue change places
bool TTextureResourceHAL::CreateFromMemory4444(unsigned int width, unsigned int height, unsigned int mipLevels, void* data)
{
    unsigned short* source = static_cast<unsigned short*>(data);
    HRESULT result = static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice()->CreateTexture(width, height, mipLevels, 0, D3DFMT_A4R4G4B4, 1, &m_pD3DTexture);
    TRenderD3DInterface::TD3DAssert(result, 0);
    if (result >= 0)
    {
        D3DLOCKED_RECT lockedRect;
        m_pD3DTexture->LockRect(0, &lockedRect, 0, D3DLOCK_NOSYSLOCK | 0x8000);
        TRenderD3DInterface::TD3DAssert(result, 0);
        unsigned short* target = static_cast<unsigned short*>(lockedRect.pBits);
        for (unsigned int y = 0; y < height; y++)
        {
            for (unsigned int x = 0; x < width; x++)
            {
                unsigned int pixel = *source++;
                unsigned int red = pixel & 0xF;
                unsigned int green = pixel & 0xF0;
                unsigned int blue = (pixel >> 8) & 0xF;
                unsigned int alpha = pixel & 0xF000;
                *target++ = blue | green | (red << 8) | alpha;
            }
        }
        m_pD3DTexture->UnlockRect(0);
        if (mipLevels == 0)
        {
            D3DXFilterTexture(m_pD3DTexture, 0, 0, D3DX_DEFAULT_SIZE);
            TSystem::MemSet(&m_iWidth, 0, 0x14);
            m_iWidth = width;
            m_iHeight = height;
        }
    }
    return true;
}

// 8 bits a colour and 8 bits alpha; red and blue change places
bool TTextureResourceHAL::CreateFromMemory8888(unsigned int width, unsigned int height, unsigned int mipLevels, void* data)
{
    unsigned int* source = static_cast<unsigned int*>(data);
    HRESULT result = static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice()->CreateTexture(width, height, mipLevels, 0, D3DFMT_A8R8G8B8, 1, &m_pD3DTexture);
    TRenderD3DInterface::TD3DAssert(result, 0);
    if (result >= 0)
    {
        D3DLOCKED_RECT lockedRect;
        m_pD3DTexture->LockRect(0, &lockedRect, 0, D3DLOCK_NOSYSLOCK | 0x8000);
        TRenderD3DInterface::TD3DAssert(result, 0);
        unsigned int* target = static_cast<unsigned int*>(lockedRect.pBits);
        for (unsigned int y = 0; y < height; y++)
        {
            for (unsigned int x = 0; x < width; x++)
            {
                unsigned int pixel = *source++;
                unsigned int red = pixel & 0xFF;
                unsigned int green = (pixel >> 8) & 0xFF;
                unsigned int blue = (pixel >> 16) & 0xFF;
                unsigned int alpha = pixel & 0xFF000000;
                *target++ = blue | (green << 8) | (red << 16) | alpha;
            }
        }
        m_pD3DTexture->UnlockRect(0);
        if (mipLevels == 0)
        {
            D3DXFilterTexture(m_pD3DTexture, 0, 0, D3DX_DEFAULT_SIZE);
            TSystem::MemSet(&m_iWidth, 0, 0x14);
            m_iWidth = width;
            m_iHeight = height;
        }
    }
    return true;
}

// 24 bits a pixel, blue last
bool TTextureResourceHAL::CreateFromMemory888(unsigned int width, unsigned int height, unsigned int mipLevels, void* data)
{
    unsigned char* source = static_cast<unsigned char*>(data);
    HRESULT result = static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice()->CreateTexture(width, height, mipLevels, 0, D3DFMT_X8R8G8B8, 1, &m_pD3DTexture);
    TRenderD3DInterface::TD3DAssert(result, 0);
    if (result >= 0)
    {
        D3DLOCKED_RECT lockedRect;
        m_pD3DTexture->LockRect(0, &lockedRect, 0, D3DLOCK_NOSYSLOCK | 0x8000);
        TRenderD3DInterface::TD3DAssert(result, 0);
        unsigned char* target = static_cast<unsigned char*>(lockedRect.pBits);
        for (unsigned int y = 0; y < height; y++)
        {
            for (unsigned int x = 0; x < width; x++)
            {
                unsigned char red = source[0];
                unsigned char green = source[1];
                unsigned char blue = source[2];
                source += 3;
                target[0] = blue;
                target[1] = green;
                target[2] = red;
                target[3] = 255;
                target += 4;
            }
        }
        m_pD3DTexture->UnlockRect(0);
        if (mipLevels == 0)
        {
            D3DXFilterTexture(m_pD3DTexture, 0, 0, D3DX_DEFAULT_SIZE);
            TSystem::MemSet(&m_iWidth, 0, 0x14);
            m_iWidth = width;
            m_iHeight = height;
        }
    }
    return true;
}

bool TTextureResourceHAL::CreateFromMemoryDDS(unsigned int width, unsigned int height, unsigned int mipLevels, void* data)
{
    HRESULT result = D3DXCreateTextureFromFileInMemoryEx(static_cast<TRenderD3DInterface*>(TResource::GetRenderer())->GetD3DDevice(), data, m_uiDataSize, D3DX_DEFAULT_SIZE, D3DX_DEFAULT_SIZE,
                                                         mipLevels, 0, 0, 1, D3DX_DEFAULT_SIZE, D3DX_DEFAULT_SIZE, 0, &m_iWidth, 0, &m_pD3DTexture);
    TRenderD3DInterface::TD3DAssert(result, 0);
    if (result != 0)
    {
        return false;
    }
    return true;
}

} // namespace Toshi
