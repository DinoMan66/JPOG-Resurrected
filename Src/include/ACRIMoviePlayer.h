// ACRIMoviePlayer (SimJP.exe)
#ifndef ACRIMOVIEPLAYER_H
#define ACRIMOVIEPLAYER_H

#include "AMoviePlayer.h"
#include "TCString.h"

struct IDirectSound;

namespace Toshi
{
class TVector2;
class TTextureResource;
class TSpriteMaterial;

// A playback handle of the CRI library: a COM-like object with C functions (the object is the first argument).
struct CRIPlayer;
struct CRIPlayerVtbl
{
    void* m_apUnk00[5];
    void (__cdecl* Destroy)(CRIPlayer* player);                                 // 0x14, name: caller (ShutdownMoviePlayer)
    void (__cdecl* StartFile)(CRIPlayer* player, const char* fileName);         // 0x18, name: caller (LoadMovie)
    void (__cdecl* Stop)(CRIPlayer* player);                                    // 0x1C, name: caller (StopMovie)
    int (__cdecl* GetStatus)(CRIPlayer* player);                                // 0x20, name: caller (Update)
};
struct CRIPlayer
{
    CRIPlayerVtbl* m_pVtbl;
};

// The frame the library returns; the movie player only reads its size.
struct CRIFrame
{
    /* 0x00 */ void* m_pBits;
    /* 0x04 */ int m_unk04;
    /* 0x08 */ int m_iWidth;
    /* 0x0C */ int m_iHeight;
    /* 0x10 */ unsigned char m_unk10[0x30];
};

struct CRIPlaybackTime
{
    /* 0x00 */ int m_unk00[5];
};

class ACRIMoviePlayer : public AMoviePlayer
{
public:
    ACRIMoviePlayer();
    virtual ~ACRIMoviePlayer();

    virtual bool InitializeMoviePlayer();
    virtual bool ShutdownMoviePlayer();
    virtual bool Update(float deltaTime);
    virtual bool StartMovie(char* filename, bool loop, char* subtitles, bool b);
    virtual bool StopMovie();
    virtual bool IsMoviePlaying();
    virtual bool RenderToFrameBuffer();
    virtual void SetLocaleInfoA(char* locale);
    virtual bool Render();
    virtual bool GetTextureUVs(TVector2& uvMin, TVector2& uvMax);
    virtual bool RenderToTexture(TTextureResource* texture);
    virtual TTextureResource* GetTexture();
    virtual void SetLocaleInfoAIX(char* locale);

    bool InitializeVideoResource();
    bool InitializeAudioResource();
    bool FreeAudioResource();
    bool FreeVideoResource();
    bool LoadMovie(char* filename);
    bool InitializeDolby();
    bool FreeDolby();
    unsigned char* GetFrameBufferBits();
    int GetFrameBufferWidth();
    int GetFrameBufferHeight();

public:
    // What InitializeMoviePlayer fills in before it calls the library (the library's own names are not known)
    struct CRISetup
    {
        /* 0x00 */ float m_fFrameRate;          // name: guess (60.0)
        /* 0x04 */ int m_unk04;
        /* 0x08 */ int m_unk08;
        /* 0x0C */ int m_unk0C;
        /* 0x10 */ unsigned char m_unk10[0x10];
    };
    struct CRIPlayerSetup
    {
        /* 0x00 */ int m_unk00;
        /* 0x04 */ int m_unk04;                 // 6000000
        /* 0x08 */ int m_iWidth;                // name: guess (640)
        /* 0x0C */ int m_iHeight;               // name: guess (480)
        /* 0x10 */ int m_unk10;
        /* 0x14 */ int m_unk14;
        /* 0x18 */ void* m_pWorkArea;           // name: caller (InitializeMoviePlayer)
        /* 0x1C */ int m_iWorkAreaSize;         // name: caller (InitializeMoviePlayer)
        /* 0x20 */ int m_unk20;                 // 0x11
        /* 0x24 */ unsigned char m_unk24[0xC];
    };

private:
    static void __cdecl CRI_err_func(void* object, char* message);
    void ConvertARGBToRGBA(unsigned char* bits, int width, int height);

    /* 0x10 */ IDirectSound* m_pDirectSound;           // name: caller (InitializeAudioResource)
    /* 0x14 */ int m_unk14;
    /* 0x18 */ unsigned char m_unk18[0x8];
    /* 0x20 */ CRISetup m_oSetup;                      // name: guess (InitializeMoviePlayer fills it and hands it to the library)
    /* 0x40 */ CRIPlayerSetup m_oPlayerSetup;          // name: guess (InitializeMoviePlayer: the player is made from it)
    /* 0x70 */ CRIPlayer* m_pPlayer;
    /* 0x74 */ CRIFrame m_oFrame;
    /* 0xB4 */ int m_iFrameBufferWidth;
    /* 0xB8 */ int m_iFrameBufferHeight;
    /* 0xBC */ int m_iVideoWidth;
    /* 0xC0 */ int m_iVideoHeight;
    /* 0xC4 */ TTextureResource* m_pTexture;
    /* 0xC8 */ TCString m_unkC8;
    /* 0xD0 */ char m_szFileName[0x100];               // name: caller (StartMovie)
    /* 0x1D0 */ char m_szSubtitles[0x100];             // name: caller (StartMovie)
    /* 0x2D0 */ float m_unk2D0;
    /* 0x2D4 */ TSpriteMaterial* m_pMaterial;          // name: caller (InitializeVideoResource)
};
}

#endif
