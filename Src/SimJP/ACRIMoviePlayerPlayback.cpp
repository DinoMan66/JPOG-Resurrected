// ACRIMoviePlayer: starting, updating and stopping a movie with the CRI library.
#include "ACRIMoviePlayer.h"
#include "TMemory.h"
#include "TResource.h"
#include "TTextureResource.h"
#include "TTextureResourceHAL.h"
#include "d3d8min.h"
#include "D3DLockedRect.h"
#include "TSystem.h"
#include "TRenderD3DInterface.h"
#include "TMSWindow.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGUISystem.h"
#include "TTextureFactory.h"
#include "TSpriteShader.h"
#include "TFile.h"

extern "C" __declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);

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
extern "C" void __cdecl f6d7570(IDirectSound* directSound);    // hands the sound device to the library
extern "C" void __cdecl f6d7540(int value);
extern "C" void __cdecl f6d75b0(const char* path, int value);
extern "C" int __cdecl f6d75c0(const char* path, int a, int b, int c);
extern "C" void __cdecl f6d7600(int handle);
extern "C" void __cdecl f6d7af0(int value);
extern "C" void __cdecl f6d79b0(void (__cdecl* function)(void* object, char* message), void* object);
extern "C" void __cdecl f6ea4b0(Toshi::ACRIMoviePlayer::CRISetup* setup);
extern "C" int __cdecl f6eac60(Toshi::ACRIMoviePlayer::CRIPlayerSetup* setup);
extern "C" Toshi::CRIPlayer* __cdecl f6eaee0(Toshi::ACRIMoviePlayer::CRIPlayerSetup* setup);

extern AApplication g_oTheApp;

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
        tfree(m_oPlayerSetup.m_pWorkArea);
        m_oPlayerSetup.m_pWorkArea = 0;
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

bool ACRIMoviePlayer::InitializeMoviePlayer()
{
    if (m_bInitialized)
    {
        return false;
    }
    f6d7540(0);
    TCString path;
    path = static_cast<const char*>(TFileManager::GetFileManager()->GetWorkingDirectory());
    path = static_cast<const char*>(TFileManager::GetFileManager()->GetSystemPath());
    f6d75b0("Data\\Movies\\", 0);
    f6d75b0("\\Data\\Movies\\", 0);
    m_unk14 = f6d75c0("Data\\Movies\\", 0, 0, 0);
    f6d7600(m_unk14);
    InitializeAudioResource();
    InitializeVideoResource();
    f6d7af0(0);
    f6d79b0(CRI_err_func, this);
    TSystem::MemSet(&m_oSetup, 0, sizeof(m_oSetup));
    m_oSetup.m_fFrameRate = 60.0f;
    m_oSetup.m_unk04 = 1;
    m_oSetup.m_unk08 = 1;
    m_oSetup.m_unk0C = 0;
    f6ea4b0(&m_oSetup);
    TSystem::MemSet(&m_oPlayerSetup, 0, sizeof(m_oPlayerSetup));
    m_oPlayerSetup.m_unk20 = 0x11;
    m_oPlayerSetup.m_unk00 = 1;
    m_oPlayerSetup.m_unk04 = 6000000;
    m_oPlayerSetup.m_iWidth = 640;
    m_oPlayerSetup.m_iHeight = 480;
    m_oPlayerSetup.m_unk10 = 1;
    m_oPlayerSetup.m_unk14 = 1;
    m_oPlayerSetup.m_iWorkAreaSize = f6eac60(&m_oPlayerSetup);
    m_oPlayerSetup.m_pWorkArea = tmalloc(m_oPlayerSetup.m_iWorkAreaSize, 0, -1);
    m_pPlayer = f6eaee0(&m_oPlayerSetup);
    if (m_pPlayer && m_oPlayerSetup.m_pWorkArea)
    {
        m_bInitialized = true;
    }
    else
    {
        m_bInitialized = false;
    }
    return false;
}

// An empty texture of the size of the frame buffer, and a material for the GUI's sprite shader that draws it
bool ACRIMoviePlayer::InitializeVideoResource()
{
    TSpriteShader* shader = AGUISystem::GetGUISystem()->GetShader();
    if (m_pTexture)
    {
        return false;
    }
    TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    TTextureFactory* factory = static_cast<TTextureFactory*>(renderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(18)));
    void* data = tmalloc(m_iFrameBufferWidth * 4 * m_iFrameBufferHeight, 0, -1);
    TSystem::MemSet(data, 0, m_iFrameBufferWidth * 4 * m_iFrameBufferHeight);
    m_pTexture = factory->CreateTextureFromMemory(data, m_iFrameBufferWidth * 4 * m_iFrameBufferHeight, 32, m_iFrameBufferWidth, m_iFrameBufferHeight);
    m_pTexture->SetAddressModeMode(static_cast<TTextureResource::ADDRESSMODE>(2));
    m_pTexture->Validate();
    tfree(data);
    m_pMaterial = shader->CreateMaterial(0);
    m_pMaterial->Create();
    m_pMaterial->SetTexture(m_pTexture);
    m_pMaterial->vf12(0);
    m_pMaterial->Validate();
    return false;
}

bool ACRIMoviePlayer::InitializeAudioResource()
{
    TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    if (!m_bDoAudio)
    {
        f6d7570(0);
    }
    if (DirectSoundCreate(0, &m_pDirectSound, 0) >= 0)
    {
        m_pDirectSound->SetCooperativeLevel(static_cast<TRenderD3DInterface*>(renderer)->GetMSWindow()->GetHWND(), 2);
        f6d7570(m_pDirectSound);
    }
    else
    {
        m_pDirectSound = 0;
        f6d7570(0);
    }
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
