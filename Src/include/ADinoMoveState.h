// ADinoMoveState (SimJP.exe): the state of moving a dinosaur.
#ifndef ADINOMOVESTATE_H
#define ADINOMOVESTATE_H
#include "AFeatureLock.h"
#include "ALocator.h"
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

class AAnimatableObject;
class AParticles;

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
    // name: guess; OnActivate tests a bool, not the pointer (only then does the compiler keep the case without a dinosaur first)
    bool HasDinosaur() const { return m_pDinosaur != 0; }

    /* 0x60 */ AUnitDinosaur* m_pDinosaur;
    /* 0x64 */ Toshi::TVector3 m_oStartPosition;     // name: caller (OnRemoval puts the dinosaur back there)
    /* 0x70 */ bool m_bCanPlace;                     // name: guess (ProcessCommand)
    /* 0x74 */ AAnimatableObject* m_pHelicopterModel;  // name: guess (a model the constructor makes; the state plays a helicopter sound)
    /* 0x78 */ AParticles* m_pParticles;             // name: caller (OnRemoval)
    /* 0x7C */ unsigned char m_unk7C[0xC];
    /* 0x88 */ ALocator m_oLocator88;                // four locators, made one by one in the constructor
    /* 0xA8 */ ALocator m_oLocatorA8;
    /* 0xC8 */ ALocator m_oLocatorC8;
    /* 0xE8 */ ALocator m_oLocatorE8;
    /* 0x108 */ int m_unk108;
    /* 0x10C */ int m_iHelicopterSound;
    /* 0x110 */ int m_unk110;
    /* 0x114 */ bool m_bLoadGameAllowed;             // names: caller (OnRemoval gives the features back)
    /* 0x115 */ bool m_bSaveGameAllowed;
    /* 0x116 */ AFeatureLock m_oFeatureLock;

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
