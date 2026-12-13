// ACRIMoviePlayer (SimJP.exe)
#ifndef ACRIMOVIEPLAYER_H
#define ACRIMOVIEPLAYER_H

namespace Toshi
{
class TVector2;
class TTextureResource;

class ACRIMoviePlayer
{

public:
    unsigned char* GetFrameBufferBits();

public:
    bool FreeDolby();

public:
    bool InitializeDolby();

public:
    virtual Toshi::TTextureResource* GetTexture();
    int GetFrameBufferHeight();
    int GetFrameBufferWidth();

private:
    /* 0x04 */ unsigned char m_unk04;
    /* 0x05 */ unsigned char m_unk05[0xAF];
    /* 0xB4 */ int m_iFrameBufferWidth;
    /* 0xB8 */ int m_iFrameBufferHeight;
    /* 0xBC */ int m_iVideoWidth;
    /* 0xC0 */ int m_iVideoHeight;
    /* 0xC4 */ Toshi::TTextureResource* m_pTexture;

public:
    virtual bool IsMoviePlaying();

private:
    static void __cdecl CRI_err_func(void* object, char* message);

public:
    virtual bool GetTextureUVs(TVector2& uvMin, TVector2& uvMax);
};
}

#endif
