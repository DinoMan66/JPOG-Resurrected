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

class AUnitDinosaur;

class ADinoMoveState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ADinoMoveState)

public:
    ADinoMoveState(AUnitDinosaur* dinosaur);
    virtual ~ADinoMoveState();

protected:
    void OffsetPosition(Toshi::TVector3& position, const Toshi::TVector3& offset);

public:
    virtual void OnDeactivate();

private:
    /* 0x60 */ int m_unk60;
    /* 0x64 */ Toshi::TVector3 m_oStartPosition;     // name: caller (OnRemoval puts the dinosaur back there)
    /* 0x70 */ bool m_bCanPlace;                     // name: guess (ProcessCommand)
    /* 0x74 */ unsigned char m_unk74[0x98];
    /* 0x10C */ int m_iHelicopterSound;
    /* 0x110 */ int m_unk110;

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* inputMap);

protected:
    void SetHelicopterSoundPos(Toshi::TVector3 const&);

protected:
    void SetHelicopterSoundVol(float);
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();
};

#endif
