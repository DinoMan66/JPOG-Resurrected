// ADinoMoveState (SimJP.exe): the state of moving a dinosaur.
#ifndef ADINOMOVESTATE_H
#define ADINOMOVESTATE_H
#include "AScrollingState.h"
#include "TObject.h"
#include "TVector.h"

namespace Toshi
{
class TVector3;
}

using Toshi::TClass;
using Toshi::TObject;

class ADinoMoveState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ADinoMoveState)

protected:
    void OffsetPosition(Toshi::TVector3& position, const Toshi::TVector3& offset);

public:
    virtual void OnDeactivate();

private:
    /* 0x60 */ unsigned char m_unk60[0xAC];
    /* 0x10C */ int m_iHelicopterSound;
    /* 0x110 */ int m_unk110;

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* inputMap);

protected:
    void SetHelicopterSoundPos(Toshi::TVector3 const&);

protected:
    void SetHelicopterSoundVol(float);
};

#endif
