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
public:
    AMoviePlayer();
    virtual ~AMoviePlayer();

    // virtual functions in the original vtable order
    virtual bool InitializeMoviePlayer();                                       // 1
    virtual bool ShutdownMoviePlayer();
    virtual bool Update(float deltaTime);
    virtual bool StartMovie(char* filename, bool loop, char* subtitles, bool b);
    virtual bool CloseMovie();
    virtual bool StopMovie();
    virtual bool PauseMovie(bool pause);
    virtual bool IsMoviePlaying();
    virtual bool IsPaused();
    virtual bool RenderToFrameBuffer();                                         // 10
    virtual bool IsInitialized();
    virtual void SetLocaleInfoA(char* locale);
    virtual bool FrameReady();
    virtual void RenderMovie(bool render);
    virtual bool Render();
    virtual bool Render_BackBufferBlit();
    virtual void SetDoAudio(bool doAudio);
    virtual void SetDoVideo(bool doVideo);
    virtual void SetFullScreen(bool fullScreen);
    virtual void SetFrameReady(bool ready);                                     // 20

private:
    virtual bool GetTextureUVs(Toshi::TVector2& uvMin, Toshi::TVector2& uvMax);
    virtual bool IsFullScreen();
    virtual bool RenderToTexture(Toshi::TTextureResource* texture);
    virtual Toshi::TTextureResource* GetTexture();

protected:
    /* 0x04 */ bool m_unk04;
    /* 0x05 */ bool m_bInitialized;
    /* 0x06 */ bool m_bLoop;                         // name: caller (the derived players keep StartMovie's second argument)
    /* 0x07 */ bool m_bFrameReady;
    /* 0x08 */ bool m_bFullScreen;
    /* 0x09 */ bool m_bDoAudio;
    /* 0x0A */ bool m_bDoVideo;
    /* 0x0B */ bool m_bPaused;
    /* 0x0C */ bool m_bRenderMovie;
};
}

#endif
