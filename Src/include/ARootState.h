// ARootState (SimJP.exe): one state of the game's top-level state machine.
#ifndef AROOTSTATE_H
#define AROOTSTATE_H
#include "TObject.h"
#include "AGUISystem.h"

#include "TInputInterface.h"
class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class ARootState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARootState)

public:
    virtual bool ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual bool ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual bool OnUpdate(float deltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void Render();
    virtual bool ParentAllowed(ARootState& parent);
    virtual void FlushUnitProxy();
    AGUIGameHUD& GetHUDState();
    ARootState* GetParent() const;
    ARootState& GetCurrent();

private:
    void SetParent(ARootState& parent);

private:
    /* 0x04 */ ARootState* m_pParent;
    /* 0x08 */ ARootState* m_pChild;
    /* 0x0C */ bool m_bAllowExit;
    /* 0x0D */ unsigned char m_unk0D[3];
    /* 0x10 */ AGUIGameHUD m_oHUDState;

    friend class ARootStateController;

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

protected:
    void PlayTransitionSound(int);

public:
    ARootState();
    virtual ~ARootState();
};

#endif
