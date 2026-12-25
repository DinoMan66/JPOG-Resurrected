// ABINKMoviePlayer (SimJP.exe): plays the Bink movies of the game.
#ifndef ABINKMOVIEPLAYER_H
#define ABINKMOVIEPLAYER_H
#include "AMoviePlayer.h"

struct BINK;
struct IDirectSound;

namespace Toshi
{
class TVector2;
class TTextureResource;
class TSpriteMaterial;

class ABINKMoviePlayer : public AMoviePlayer
{
public:
    enum { NUM_TILES = 6 };

    // One of the textures the frame is split into, and where it goes on the screen.
    struct Tile
    {
        /* 0x00 */ TTextureResource* m_pTexture;       // name: caller (InitializeVideoResource)
        /* 0x04 */ TSpriteMaterial* m_pMaterial;       // name: caller (InitializeVideoResource)
        /* 0x08 */ float m_fLeft;
        /* 0x0C */ float m_fTop;
        /* 0x10 */ float m_fWidth;
        /* 0x14 */ float m_fHeight;
        /* 0x18 */ float m_fU0;
        /* 0x1C */ float m_fV0;
        /* 0x20 */ float m_fU1;
        /* 0x24 */ float m_fV1;
    };

    ABINKMoviePlayer();
    virtual ~ABINKMoviePlayer();

    virtual bool InitializeMoviePlayer();
    virtual bool ShutdownMoviePlayer();
    virtual bool Update(float deltaTime);
    virtual bool StartMovie(char* filename, bool loop, char* subtitles, bool b);
    virtual bool CloseMovie();
    virtual bool StopMovie();
    virtual bool IsMoviePlaying();
    virtual void SetLocaleInfoA(char* locale);
    virtual bool Render();
    virtual bool GetTextureUVs(TVector2& uvMin, TVector2& uvMax);
    virtual bool RenderToTexture(TTextureResource* texture);
    virtual TTextureResource* GetTexture();
    virtual bool InitializeVideoResource();                                     // 25
    virtual bool InitializeAudioResource();
    virtual bool FreeVideoResource();
    virtual bool FreeAudioResource();
    virtual bool LoadMovie(char* filename);
    virtual bool RenderToFrameBuffer();
    virtual bool RenderToFrameBuffer(unsigned char* bits, int width, int height, int pitch, int left, int top, int sourceLeft, int sourceTop);
    virtual unsigned char* GetFrameBufferBits();
    virtual int GetFrameBufferWidth();
    virtual int GetFrameBufferHeight();
    virtual bool CanRenderTiles();
    virtual bool GetBuffer();                                                   // 35
    virtual bool ReleaseBuffer();

    void BinkSleep(int microseconds);
    bool RenderToTiles();
    TTextureResource* GetCurrentTexture();
    void SetCurrentTexture(TTextureResource* texture);

private:
    static void __stdcall RADMEMFREE(void* memory);
    static void* __stdcall RADMEMALLOC(unsigned long size);

    /* 0x10 */ char m_szFileName[0x100];               // name: caller (StartMovie)
    /* 0x110 */ char m_szSubtitles[0x100];             // name: caller (StartMovie)
    /* 0x210 */ bool m_unk210;
    /* 0x211 */ bool m_unk211;
    /* 0x212 */ bool m_unk212;
    /* 0x213 */ bool m_unk213;
    /* 0x214 */ bool m_unk214;
    /* 0x218 */ BINK* m_pBink;
    /* 0x21C */ int m_unk21C;
    /* 0x220 */ int m_iFrame;                          // name: caller (RenderToTexture compares it with the frame count)
    /* 0x224 */ int m_iFrameBufferWidth;
    /* 0x228 */ int m_iFrameBufferHeight;
    /* 0x22C */ int m_iVideoWidth;
    /* 0x230 */ int m_iVideoHeight;
    /* 0x234 */ unsigned char* m_pFrameBufferBits;
    /* 0x238 */ unsigned char m_unk238[0x8];
    /* 0x240 */ TTextureResource* m_apTextures[2];     // the original's size: GetCurrentTexture indexes it with m_iCurrentTexture
    /* 0x248 */ TTextureResource* m_apTileTextures[NUM_TILES];
    /* 0x260 */ TSpriteMaterial* m_apTileMaterials[NUM_TILES];
    /* 0x278 */ IDirectSound* m_pDirectSound;          // name: caller (InitializeAudioResource)
    /* 0x27C */ int m_iCurrentTexture;
    /* 0x280 */ Tile m_aTiles[NUM_TILES];
};
}

#endif
