// ABINKMoviePlayer (SimJP.exe)
#ifndef ABINKMOVIEPLAYER_H
#define ABINKMOVIEPLAYER_H

namespace Toshi
{
class TVector2;
class TTextureResource;

class ABINKMoviePlayer
{

public:
    virtual bool CanRenderTiles();

public:
    virtual bool CloseMovie();

public:
    virtual int GetFrameBufferHeight();
    virtual int GetFrameBufferWidth();
    virtual unsigned char* GetFrameBufferBits();

private:
    /* 0x04 */ unsigned char m_unk04[0x20C];
    /* 0x210 */ bool m_unk210;
    /* 0x211 */ unsigned char m_unk211[0x7];
    /* 0x218 */ struct BINK* m_pBink;
    /* 0x21C */ unsigned char m_unk21C[0x8];
    /* 0x224 */ int m_iFrameBufferWidth;
    /* 0x228 */ int m_iFrameBufferHeight;
    /* 0x22C */ int m_iVideoWidth;
    /* 0x230 */ int m_iVideoHeight;
    /* 0x234 */ unsigned char* m_pFrameBufferBits;
    /* 0x238 */ unsigned char m_unk238[0x8];
    /* 0x240 */ Toshi::TTextureResource* m_apTextures[15];
    /* 0x27C */ int m_iCurrentTexture;

public:
    Toshi::TTextureResource* GetCurrentTexture();
    virtual Toshi::TTextureResource* GetTexture();

public:
    virtual bool GetBuffer();

public:
    virtual bool IsMoviePlaying();
    virtual bool LoadMovie(char* filename);

private:
    static void __stdcall RADMEMFREE(void* memory);

public:
    virtual bool GetTextureUVs(TVector2& uvMin, TVector2& uvMax);
};
}

#endif
