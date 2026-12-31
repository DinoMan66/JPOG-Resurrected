// ABINKMoviePlayer: starting, updating and stopping a movie.
#include "ABINKMoviePlayer.h"
#include "BinkAudioVideo.h"
#include "TMemory.h"
#include "TResource.h"
#include "TTextureResource.h"
#include "TTextureResourceHAL.h"
#include "TSpriteShaderD3D.h"
#include "d3d8min.h"
#include "D3DLockedRect.h"
#include "TSystem.h"
#include "TTextureFactory.h"
#include "TRenderInterface.h"
#include "TRenderD3DInterface.h"
#include "TMSWindow.h"
#include "AApplication.h"
#include "ARootTask.h"

extern "C" __declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);

extern "C" char* __cdecl strcpy(char* destination, const char* source);

struct IDirectSound
{
    virtual long __stdcall QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateSoundBuffer(const void* description, void** buffer, void* outer) = 0;
    virtual long __stdcall GetCaps(void* caps) = 0;
    virtual long __stdcall DuplicateSoundBuffer(void* original, void** duplicate) = 0;
    virtual long __stdcall SetCooperativeLevel(HWND window, unsigned long level) = 0;
};

extern "C" long __stdcall DirectSoundCreate(const void* device, IDirectSound** directSound, void* outer);

extern AApplication g_oTheApp;
extern bool g_853a60;

namespace Toshi
{

ABINKMoviePlayer::ABINKMoviePlayer()
{
    m_unk210 = true;
    m_unk211 = false;
    m_pBink = 0;
    m_unk21C = 0;
    m_iFrameBufferWidth = 0;
    m_iFrameBufferHeight = 0;
    m_pFrameBufferBits = 0;
    RADSetMemory(RADMEMALLOC, RADMEMFREE);
    for (int i = 0; i < 2; i++)
    {
        m_apTextures[i] = 0;
    }
    for (int tile = 0; tile < NUM_TILES; tile++)
    {
        m_apTileTextures[tile] = 0;
    }
    m_iCurrentTexture = 0;
    SetFrameReady(false);
}

ABINKMoviePlayer::~ABINKMoviePlayer()
{
}

bool ABINKMoviePlayer::InitializeMoviePlayer()
{
    if (!m_unk211)
    {
        InitializeAudioResource();
        InitializeVideoResource();
        m_unk211 = true;
    }
    return false;
}

bool ABINKMoviePlayer::ShutdownMoviePlayer()
{
    if (m_unk211 == true)
    {
        FreeAudioResource();
        FreeVideoResource();
        m_unk211 = false;
        SetFrameReady(false);
        m_unk212 = false;
        m_unk210 = true;
    }
    return false;
}

bool ABINKMoviePlayer::FreeVideoResource()
{
    for (int i = 0; i < NUM_TILES; i++)
    {
        m_apTileTextures[i]->DestroyResource();
        m_apTileTextures[i] = 0;
        m_apTileMaterials[i]->DestroyResource();
        m_apTileMaterials[i] = 0;
    }
    return true;
}

bool ABINKMoviePlayer::FreeAudioResource()
{
    if (m_pDirectSound)
    {
        m_pDirectSound->Release();
    }
    return true;
}

bool ABINKMoviePlayer::Update(float deltaTime)
{
    if (m_unk210)
    {
        return true;
    }
    if (!m_pBink)
    {
        return true;
    }
    m_unk214 = false;
    BinkService(m_pBink);
    if (!BinkWait(m_pBink))
    {
        m_unk213 = true;
        RenderToFrameBuffer();
        return true;
    }
    m_unk213 = false;
    BinkSleep(500);
    return false;
}

bool ABINKMoviePlayer::InitializeAudioResource()
{
    TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    if (DirectSoundCreate(0, &m_pDirectSound, 0) >= 0)
    {
        m_pDirectSound->SetCooperativeLevel(static_cast<TRenderD3DInterface*>(renderer)->GetMSWindow()->GetHWND(), 2);
        BinkSetSoundSystem(BinkOpenDirectSound, reinterpret_cast<unsigned long>(m_pDirectSound));
    }
    else
    {
        m_pDirectSound = 0;
    }
    return true;
}

bool ABINKMoviePlayer::StartMovie(char* filename, bool loop, char* subtitles, bool b)
{
    g_oTheApp.GetRootTask()->GetRenderInterface();
    m_bLoop = loop;
    if (filename)
    {
        strcpy(m_szFileName, filename);
    }
    else
    {
        TSystem::MemSet(m_szFileName, 0, sizeof(m_szFileName));
    }
    if (subtitles)
    {
        strcpy(m_szSubtitles, subtitles);
    }
    else
    {
        TSystem::MemSet(m_szSubtitles, 0, sizeof(m_szSubtitles));
    }
    char path[0x104];
    if (b == true)
    {
        SetLocaleInfoA(path);
    }
    else
    {
        sprintf(path, "Data\\Movies\\%s.bik", m_szFileName);
    }
    m_unk212 = false;
    m_unk213 = true;
    SetFrameReady(false);
    m_iFrame = 0;
    if (m_bDoAudio == true)
    {
        m_pBink = BinkOpen(path, 0);
    }
    else
    {
        BinkSetSoundTrack(0, 0);
        m_pBink = BinkOpen(path, 0x4000);
    }
    if (!m_pBink)
    {
        return false;
    }
    InitializeMoviePlayer();
    m_iVideoWidth = m_pBink->Width;
    m_iVideoHeight = m_pBink->Height;
    if (!GetCurrentTexture())
    {
        TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
        TTextureFactory* factory = static_cast<TTextureFactory*>(renderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(18)));
        void* data = tmalloc(1024 * 512 * 4, 0, -1);
        TSystem::MemSet(data, 0xFF, 1024 * 512 * 4);
        TTextureResource* texture = factory->CreateEx(data, 1024 * 512 * 4, 1024, 512, 1, static_cast<TTEXTURERESOURCEFORMAT>(1), 32);
        if (texture)
        {
            texture->SetAddressModeMode(static_cast<TTextureResource::ADDRESSMODE>(2));
            texture->Validate();
            m_iFrameBufferWidth = 1024;
            m_iFrameBufferHeight = 512;
            SetCurrentTexture(texture);
        }
        tfree(data);
    }
    if (!m_bDoAudio)
    {
        BinkSetSoundOnOff(m_pBink, 0);
    }
    RenderMovie(true);
    m_unk210 = false;
    return true;
}

bool ABINKMoviePlayer::StopMovie()
{
    SetFrameReady(false);
    if (!m_unk210 && m_pBink)
    {
        BinkClose(m_pBink);
        m_unk210 = true;
        m_pBink = 0;
        return false;
    }
    if (!m_unk210)
    {
        BinkClose(m_pBink);
        m_unk210 = true;
        m_pBink = 0;
    }
    return false;
}

bool ABINKMoviePlayer::RenderToFrameBuffer()
{
    if (m_unk210 == true || m_unk214 == true)
    {
        return false;
    }
    RenderToTiles();
    m_unk214 = true;
    return false;
}

bool ABINKMoviePlayer::RenderToFrameBuffer(unsigned char* bits, int width, int height, int pitch, int left, int top, int sourceLeft, int sourceTop)
{
    int skip = (height - width) >> 2;
    if (skip)
    {
        if (skip > 0)
        {
            unsigned long* row = reinterpret_cast<unsigned long*>(bits) + left + top * width;
            BinkCopyToBufferRect(m_pBink, bits, height, width, left, top, sourceLeft, sourceTop, m_pBink->Width, m_pBink->Height, 0x80080005);
            for (int y = 0; y < width; y++)
            {
                unsigned long* pixel = row;
                for (int x = 0; x < width; x++)
                {
                    *pixel++ |= 0xFF000000;
                }
                row += pitch;
            }
        }
    }
    return false;
}

bool ABINKMoviePlayer::RenderToTexture(TTextureResource* texture)
{
    if (!m_pBink)
    {
        return false;
    }
    m_iVideoWidth = m_pBink->Width;
    m_iVideoHeight = m_pBink->Height;
    if (!texture || m_unk210 == true || !m_unk213)
    {
        return false;
    }
    if (g_853a60 == true)
    {
        BinkDoFrame(m_pBink);
        BinkNextFrame(m_pBink);
        return false;
    }
    m_iFrame++;
    IDirect3DTexture8* d3dTexture = static_cast<TTextureResourceHAL*>(texture)->GetD3DTexture();
    d3dTexture->GetLevelCount();
    BinkDoFrame(m_pBink);
    D3DLOCKED_RECT locked;
    if (!m_bLoop && m_iFrame == m_pBink->Frames)
    {
        d3dTexture->LockRect(0, &locked, 0, 0);
        BinkCopyToBuffer(m_pBink, locked.pBits, locked.Pitch, m_pBink->Height, 0, 0, 3);
        d3dTexture->UnlockRect(0);
        StopMovie();
        m_unk210 = true;
    }
    else
    {
        d3dTexture->LockRect(0, &locked, 0, 0);
        m_unk212 = true;
        SetFrameReady(true);
        BinkCopyToBuffer(m_pBink, locked.pBits, locked.Pitch, m_pBink->Height, 0, 0, 3);
        BinkNextFrame(m_pBink);
        d3dTexture->UnlockRect(0);
    }
    return false;
}

void ABINKMoviePlayer::SetLocaleInfoA(char* locale)
{
    TSystem::GetCStringPool();
    TSystem::GetLocale();
    sprintf(locale, "Data\\Movies\\%s.bik", m_szFileName);
}

void* __stdcall ABINKMoviePlayer::RADMEMALLOC(unsigned long size)
{
    return tmalloc(size, 0, -1);
}

void ABINKMoviePlayer::SetCurrentTexture(TTextureResource* texture)
{
    if (!m_apTextures[m_iCurrentTexture])
    {
        m_apTextures[m_iCurrentTexture] = texture;
    }
}

bool ABINKMoviePlayer::ReleaseBuffer()
{
    BinkNextFrame(m_pBink);
    return true;
}

}
