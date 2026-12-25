// ARootState (SimJP.exe): one state of the game's top-level state machine.
#ifndef AROOTSTATE_H
#define AROOTSTATE_H
#include "TObject.h"
#include "AGUISystem.h"

#include "TInputInterface.h"
#include "AGUICommands.h"
class AInputMap;
namespace Toshi
{
class TInputDevice;
class TGUIWidget;
}

using Toshi::TClass;
using Toshi::TObject;

class ARootState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARootState)

public:
    // Virtual slots 3 to 19 in the original order
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AGUIGameHUD& GetHUDState()
    {
        return m_oHUDState;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ARootState* GetParent() const
    {
        return m_pParent;
    }
    ARootState& GetCurrent();
    bool ReturnToFrontEnd();
    bool RemoveChild();
    bool AddChild(ARootState& child);
    bool IsInput(int doodad, AGUICommands::eSimJPCommandEnum command);
    AGUICommands::eSimJPCommandEnum InputToCommand(int doodad);

private:
    void SetParent(ARootState& parent);
    void ExplicitDelete();

protected:
    /* 0x04 */ ARootState* m_pParent;
    /* 0x08 */ ARootState* m_pChild;
    /* 0x0C */ bool m_bAllowExit;
    /* 0x0D */ bool m_bUnk0D;
    /* 0x0E */ bool m_bTemporary;          // name: guess (set by TransferControlTemporary; RemoveSelf then only reactivates the HUD)
    /* 0x0F */ unsigned char m_unk0F;
    /* 0x10 */ AGUIGameHUD m_oHUDState;

    friend class ARootStateController;
    friend class AGUISystem;

protected:
    void PlayTransitionSound(int);

public:
    ARootState();
    virtual ~ARootState();

    // virtual functions in the original vtable order
public:
    virtual void ProcessControllerLoss(Toshi::TInputDevice* device);
    virtual bool ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual bool ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);
    virtual bool OnUpdate(float deltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void Render();
    virtual void TransferControlTemporary(ARootState* state);
    virtual void TransferControl(ARootState* state);
    virtual void RemoveSelf();
    virtual ARootState* ReturnToState(const Toshi::TClass& stateClass);
    virtual ARootState* ReturnToExactState(const Toshi::TClass& stateClass);
    virtual bool ParentAllowed(ARootState& parent);
    virtual void FlushUnitProxy();

public:
    void SetAllowExit(bool);
};

#endif
