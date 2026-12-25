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

private:
    static void __cdecl CRI_err_func(void* object, char* message);
    void ConvertARGBToRGBA(unsigned char* bits, int width, int height);

    /* 0x10 */ IDirectSound* m_pDirectSound;           // name: caller (InitializeAudioResource)
    /* 0x14 */ int m_unk14;
    /* 0x18 */ unsigned char m_unk18[0x8];
    /* 0x20 */ int m_unk20;
    /* 0x24 */ int m_unk24;
    /* 0x28 */ int m_unk28;
    /* 0x2C */ int m_unk2C;
    /* 0x30 */ unsigned char m_unk30[0x10];
    /* 0x40 */ int m_unk40;
    /* 0x44 */ int m_unk44;
    /* 0x48 */ int m_unk48;
    /* 0x4C */ int m_unk4C;
    /* 0x50 */ int m_unk50;
    /* 0x54 */ int m_unk54;
    /* 0x58 */ void* m_pWorkArea;                      // name: caller (InitializeMoviePlayer)
    /* 0x5C */ int m_iWorkAreaSize;                    // name: caller (InitializeMoviePlayer)
    /* 0x60 */ int m_unk60;
    /* 0x64 */ unsigned char m_unk64[0xC];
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
