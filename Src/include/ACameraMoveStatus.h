// ACameraMoveStatus (SimJP.exe): plays a camera transition. The class is not named anywhere: name guess.
#ifndef ACAMERAMOVESTATUS_H
#define ACAMERAMOVESTATUS_H
#include "ACameraMove.h"

struct ACameraMoveStatus
{
    ACameraMoveStatus();
    virtual ~ACameraMoveStatus();
    void f50d8d0();
    void f511b70();
    void f511b80(ACameraMove::Transition* transition, float time);
    void f511ba0();

    /* 0x04 */ int m_unk04;
    /* 0x08 */ float m_fTime;
    /* 0x0C */ bool m_bRunning;
    /* 0x10 */ ACameraMove::Camera m_oCamera;
    /* 0x34 */ Toshi::TGenericListener m_oListener;
};

#endif
