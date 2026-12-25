// ACRIMoviePlayer: starting, updating and stopping a movie with the CRI library.
#include "ACRIMoviePlayer.h"
#include "TMemory.h"
#include "TResource.h"
#include "TTextureResource.h"
#include "TTextureResourceHAL.h"
#include "d3d8min.h"
#include "D3DLockedRect.h"
#include "TSystem.h"

extern "C" __declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);

struct IDirectSound
{
    virtual long __stdcall QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

extern "C" char* __cdecl strcpy(char* destination, const char* source);

// Functions of the CRI library, linked into the game without names.
extern "C" void __cdecl f6ebb60();
extern "C" void __cdecl f6ea6b0();
extern "C" void __cdecl f6d7da0();
extern "C" void __cdecl f6d7580();
extern "C" void __cdecl f6d75d0(int handle);
extern "C" void __cdecl f6d7560();
extern "C" void __cdecl f6d7d90();
extern "C" void __cdecl f6d7d80();
extern "C" void __cdecl f6ec420(Toshi::CRIPlayer* player, Toshi::CRIPlaybackTime* time);
extern "C" void __cdecl f6ec590(Toshi::CRIPlayer* player, const char* fileName);
extern "C" void __cdecl f6ec5f0(Toshi::CRIPlayer* player);
extern "C" void __cdecl f6ec940(Toshi::CRIPlayer* player, Toshi::CRIFrame* frame);
extern "C" void __cdecl f6ed5a0(Toshi::CRIPlayer* player, int pitch, int height);
extern "C" void __cdecl f6ed040(Toshi::CRIPlayer* player, Toshi::CRIFrame* frame, void* bits);
extern "C" void __cdecl f6ece80(Toshi::CRIPlayer* player);

namespace Toshi
{

ACRIMoviePlayer::ACRIMoviePlayer()
{
    m_unk04 = true;
    m_bInitialized = false;
    m_iFrameBufferWidth = 1024;
    m_iFrameBufferHeight = 512;
    m_pPlayer = 0;
    SetFrameReady(false);
    m_pTexture = 0;
    SetDoAudio(true);
}

ACRIMoviePlayer::~ACRIMoviePlayer()
{
}

bool ACRIMoviePlayer::ShutdownMoviePlayer()
{
    if (m_bInitialized == true)
    {
        f6ebb60();
        m_pPlayer->m_pVtbl->Destroy(m_pPlayer);
        m_pPlayer = 0;
        tfree(m_pWorkArea);
        m_pWorkArea = 0;
        f6ea6b0();
        f6d7da0();
        f6d7580();
        f6d75d0(m_unk14);
        f6d7560();
        m_bInitialized = false;
        FreeAudioResource();
        FreeVideoResource();
    }
    return false;
}

bool ACRIMoviePlayer::Update(float deltaTime)
{
    bool playing = true;
    if (m_unk04)
    {
        playing = false;
    }
    else
    {
        f6d7d90();
        f6d7d80();
        RenderToFrameBuffer();
        if (m_pPlayer->m_pVtbl->GetStatus(m_pPlayer) == 3)
        {
            CRIPlaybackTime time;
            f6ec420(m_pPlayer, &time);
            if (m_bLoop == true)
            {
                char fileName[0x100];
                sprintf(fileName, "Data\\Movies\\%s", m_szFileName);
                f6ec590(m_pPlayer, fileName);
            }
            else
            {
                m_unk04 = true;
            }
            playing = false;
        }
        if (m_pPlayer->m_pVtbl->GetStatus(m_pPlayer) == 0)
        {
            playing = false;
        }
        if (m_pPlayer->m_pVtbl->GetStatus(m_pPlayer) == 1)
        {
            playing = false;
        }
        if (m_pPlayer->m_pVtbl->GetStatus(m_pPlayer) == 4)
        {
            playing = false;
        }
    }
    return playing;
}

bool ACRIMoviePlayer::LoadMovie(char* filename)
{
    InitializeMoviePlayer();
    m_pPlayer->m_pVtbl->StartFile(m_pPlayer, "\\Projects\\SimJP\\CD\\Win\\Data\\Movies\\Intro.sfd");
    m_unk04 = false;
    return false;
}

bool ACRIMoviePlayer::StartMovie(char* filename, bool loop, char* subtitles, bool b)
{
    m_unk2D0 = 0.0f;
    m_bLoop = loop;
    SetFrameReady(false);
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
    if (!m_bInitialized)
    {
        InitializeMoviePlayer();
    }
    m_iVideoWidth = 0;
    m_iVideoHeight = 0;
    char path[0x104];
    if (m_unk04 == true && m_szFileName[0])
    {
        if (b == true)
        {
            SetLocaleInfoA(path);
        }
        else
        {
            sprintf(path, "Data\\Movies\\%s.sfd", m_szFileName);
        }
        if (m_bLoop == true)
        {
            f6ec590(m_pPlayer, path);
        }
        else
        {
            m_pPlayer->m_pVtbl->StartFile(m_pPlayer, path);
        }
        while (m_pPlayer->m_pVtbl->GetStatus(m_pPlayer) == 1)
        {
            f6d7d90();
            f6d7d80();
        }
        m_unk04 = false;
        RenderMovie(true);
    }
    return false;
}

bool ACRIMoviePlayer::StopMovie()
{
    if (m_pPlayer && !m_unk04)
    {
        CRIPlaybackTime time;
        f6ec420(m_pPlayer, &time);
        m_unk04 = true;
        if (m_bLoop)
        {
            f6ec5f0(m_pPlayer);
        }
        m_pPlayer->m_pVtbl->Stop(m_pPlayer);
        FreeDolby();
    }
    return false;
}

void ACRIMoviePlayer::SetLocaleInfoA(char* locale)
{
    TSystem::GetCStringPool();
    TSystem::GetLocale();
    sprintf(locale, "Data\\Movies\\%s.sfd", m_szFileName);
}

void ACRIMoviePlayer::SetLocaleInfoAIX(char* locale)
{
    TSystem::GetCStringPool();
    TSystem::GetLocale();
    sprintf(locale, "Data\\Movies\\%s.aix", m_szSubtitles);
}

bool ACRIMoviePlayer::RenderToTexture(TTextureResource* texture)
{
    if (!texture || m_unk04 == true)
    {
        return false;
    }
    f6ec940(m_pPlayer, &m_oFrame);
    if (!m_oFrame.m_pBits)
    {
        CRIPlaybackTime time;
        f6ec420(m_pPlayer, &time);
        return false;
    }
    SetFrameReady(true);
    m_iVideoWidth = m_oFrame.m_iWidth;
    m_iVideoHeight = m_oFrame.m_iHeight;
    IDirect3DTexture8* d3dTexture = static_cast<TTextureResourceHAL*>(texture)->GetD3DTexture();
    D3DLOCKED_RECT locked;
    d3dTexture->LockRect(0, &locked, 0, 0);
    f6ed5a0(m_pPlayer, locked.Pitch, m_oFrame.m_iHeight);
    f6ed040(m_pPlayer, &m_oFrame, locked.pBits);
    d3dTexture->UnlockRect(0);
    f6ece80(m_pPlayer);
    return true;
}

// Fills the alpha of the second row on; the original writes the whole pixel.
void ACRIMoviePlayer::ConvertARGBToRGBA(unsigned char* bits, int width, int height)
{
    unsigned long* pixel = reinterpret_cast<unsigned long*>(bits);
    if (pixel)
    {
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                pixel[4] = 0xFF;
                pixel++;
            }
        }
    }
}

bool ACRIMoviePlayer::RenderToFrameBuffer()
{
    RenderToTexture(m_pTexture);
    return false;
}

bool ACRIMoviePlayer::FreeAudioResource()
{
    if (m_pDirectSound)
    {
        m_pDirectSound->Release();
    }
    m_pDirectSound = 0;
    return false;
}

bool ACRIMoviePlayer::FreeVideoResource()
{
    m_pTexture->DestroyResource();
    m_pTexture = 0;
    return false;
}

}
