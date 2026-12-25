// AMoviePlayingState (SimJP.exe): the state that plays a movie.
#ifndef AMOVIEPLAYINGSTATE_H
#define AMOVIEPLAYINGSTATE_H
#include "TInputInterface.h"
#include "ARootState.h"
#include "TObject.h"
#include "AGUISystem.h"
#include "AGameController.h"

class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class AMoviePlayingState : public ARootState
{
    TOSHI_DECLARE_CLASS(AMoviePlayingState)

public:
    AMoviePlayingState(AGameController::MOVIE movie, const char* fileName, char* subtitles, bool loop, ARootState* nextState, bool unk24C);
    void SetInGame(bool inGame);
    virtual bool ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual void ProcessControllerLoss(Toshi::TInputDevice* device);

private:
    /* 0x48 */ char m_szFileName[0x100];        // name: caller (OnUpdate starts the movie with it)
    /* 0x148 */ char m_szSubtitles[0x100];      // name: caller (OnUpdate starts the movie with it)
    /* 0x248 */ bool m_bLoop;                   // name: caller (OnUpdate starts the movie with it)
    /* 0x249 */ bool m_bStarted;                // name: caller (OnUpdate)
    /* 0x24A */ bool m_unk24A;
    /* 0x24B */ bool m_bInGame;
    /* 0x24C */ bool m_unk24C;
    /* 0x250 */ float m_unk250;
    /* 0x254 */ ARootState* m_pNextState;       // name: caller (OnUpdate transfers control to it)
    /* 0x258 */ AGameController::MOVIE m_eMovie;
    /* 0x25C */ bool m_bControllerLost;
    /* 0x25D */ bool m_bGamePaused;             // name: caller (SetGamePaused)

public:
    virtual ~AMoviePlayingState();
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    void SetGamePaused(bool);
};

#endif
