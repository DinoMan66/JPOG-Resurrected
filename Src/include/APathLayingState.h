// APathLayingState (SimJP.exe): the state of laying a path.
#ifndef APATHLAYINGSTATE_H
#define APATHLAYINGSTATE_H
#include "AScrollingState.h"
#include "ARootState.h"
#include "TObject.h"

class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class APathLayingState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(APathLayingState)

private:
    void ResetAddPos();

private:
    /* 0x60 */ unsigned char m_unk60[0x60];
    /* 0xC0 */ int m_iStartPos;
    /* 0xC4 */ unsigned char m_unkC4[0x18];
    /* 0xDC */ int m_iAddPos;

public:
    virtual void Render();

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const*, AInputMap*);
};

#endif
