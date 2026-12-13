// AMoviePlayingState (SimJP.exe): the state that plays a movie.
#ifndef AMOVIEPLAYINGSTATE_H
#define AMOVIEPLAYINGSTATE_H
#include "TInputInterface.h"
#include "ARootState.h"
#include "TObject.h"
#include "AGUISystem.h"

class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class AMoviePlayingState : public ARootState
{
    TOSHI_DECLARE_CLASS(AMoviePlayingState)

public:
    void SetInGame(bool inGame);
    virtual bool ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual void ProcessControllerLoss(Toshi::TInputDevice* device);

private:
    /* 0x1C */ unsigned char m_unk1C[0x22F];
    /* 0x24B */ bool m_bInGame;
    /* 0x24C */ unsigned char m_unk24C[0x10];
    /* 0x25C */ bool m_bControllerLost;

public:
    virtual ~AMoviePlayingState();
};

#endif
