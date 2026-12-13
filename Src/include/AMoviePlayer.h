// AMoviePlayer (SimJP.exe)
#ifndef AMOVIEPLAYER_H
#define AMOVIEPLAYER_H

namespace Toshi
{
class TTextureResource;
class TVector2;
}

namespace Toshi
{
class AMoviePlayer
{

private:
    virtual Toshi::TTextureResource* GetTexture();

public:
    virtual bool Render_BackBufferBlit();

public:
    virtual bool Render();

public:
    virtual bool RenderToFrameBuffer();

public:
    virtual bool CloseMovie();

public:
    virtual void SetDoVideo(bool doVideo);
    virtual void RenderMovie(bool render);

private:
    /* 0x04 */ bool m_unk04;
    /* 0x05 */ bool m_bInitialized;
    /* 0x06 */ unsigned char m_unk06;
    /* 0x07 */ bool m_bFrameReady;
    /* 0x08 */ bool m_bFullScreen;
    /* 0x09 */ bool m_bDoAudio;
    /* 0x0A */ bool m_bDoVideo;
    /* 0x0B */ bool m_bPaused;
    /* 0x0C */ bool m_bRenderMovie;

public:
    virtual void SetFrameReady(bool);

public:
    virtual void SetDoAudio(bool);

public:
    virtual bool IsInitialized();

public:
    virtual bool IsPaused();

public:
    virtual bool StartMovie(char* filename, bool loop, bool skippable, bool letterbox);
    virtual bool Update(float deltaTime);

private:
    virtual bool RenderToTexture(Toshi::TTextureResource* texture);
    virtual bool GetTextureUVs(Toshi::TVector2& uvMin, Toshi::TVector2& uvMax);

private:
    virtual bool IsFullScreen();

public:
    virtual void SetFullScreen(bool fullScreen);

public:
    virtual bool FrameReady();

public:
    virtual bool StartMovie(char* filename, bool a, char* subtitles, bool b);

public:
    virtual ~AMoviePlayer() {}
    virtual void SetLocaleInfoA(char* locale);
    virtual bool IsMoviePlaying();
    virtual bool PauseMovie(bool pause);
    virtual bool StopMovie();
    virtual bool ShutdownMoviePlayer();
    virtual bool InitializeMoviePlayer();
};
}

#endif
