// AStateClasses (SimJP.exe): the game states. Only the class registration functions are decompiled so far; members and each
// direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef ASTATECLASSES_H
#define ASTATECLASSES_H
#include "AParkEventSystem.h"
#include "ABuildPlacementState.h"
#include "ASecurityCameraState.h"
#include "AFrontEndState.h"
#include "AFollowState.h"
#include "ARenderer.h"
#include "AMiniGameState.h"
#include "AGameState.h"
#include "ALoadSaveState.h"
#include "AScrollingState.h"
#include "AModalDialogState.h"
#include "ARootState.h"
#include "TObject.h"

namespace Toshi
{
class TGUIActionEvent;
}

class PGUIPushButton;

namespace Toshi
{
class TLString;
}

class AMessagePopup;

class AInputMap;

using Toshi::TClass;
using Toshi::TObject;

class ABalloonWaypointState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ABalloonWaypointState)

private:
    bool OnPreRenderEvent(ARenderer* renderer, ARenderer::PreRenderEvent* event);
    static bool __stdcall OnPreRenderEventHandler(ABalloonWaypointState* state, ARenderer* renderer, ARenderer::PreRenderEvent* event);

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const*, AInputMap*);
};

class ABuildingCamState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(ABuildingCamState)

public:
    ABuildingCamState(AUnit* unit);
    virtual ~ABuildingCamState();

private:
    /* 0x780 */ int m_unk780;
    /* 0x784 */ int m_unk784;
};

class ACreditsState : public ARootState
{
    TOSHI_DECLARE_CLASS(ACreditsState)

public:
    ACreditsState();

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const*, AInputMap*);
};

class ADemoState : public AGameState
{
    TOSHI_DECLARE_CLASS(ADemoState)

public:
    ADemoState();

private:
    /* 0x1C */ unsigned char m_unk1C[0x2C];
    /* 0x48 */ int m_unk48;
    /* 0x4C */ int m_unk4C;
    /* 0x50 */ float m_unk50;
    /* 0x54 */ int m_unk54;

public:
    virtual ~ADemoState();

public:
    bool IsFinished();
};

class ADemolishState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ADemolishState)

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();
};



class AFrontEndDemoState : public AFrontEndState
{
    TOSHI_DECLARE_CLASS(AFrontEndDemoState)

public:
    AFrontEndDemoState();

private:
    /* 0x1C */ unsigned char m_unk1C[0x34];

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual ~AFrontEndDemoState();
};

class AFrontEndMainMenuState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFrontEndMainMenuState)

public:
    AFrontEndMainMenuState();

private:
    /* 0x04 */ unsigned char m_unk04[0x148];
};

class AFrontEndOptionsState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(AFrontEndOptionsState)

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual void OnRemoval();

public:
    AFrontEndOptionsState(const Toshi::TClass* dialogClass);
    virtual ~AFrontEndOptionsState();

private:
    /* 0x04 */ unsigned char m_unk04[0x48];
    /* 0x4C */ const Toshi::TClass* m_unk4C;
};



class AGameController;
class AGameLoaderState : public ARootState
{
    TOSHI_DECLARE_CLASS(AGameLoaderState)

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual void OnRemoval();

public:
    AGameLoaderState(AGameController*& controller);
    virtual ~AGameLoaderState();

private:
    /* 0x1C */ unsigned char m_unk1C[0x2C];
    /* 0x48 */ AGameController** m_unk48;
};

class AGatePlacementState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AGatePlacementState)

public:
    virtual void OnDeactivate();
};

class AHeadOfficeDialogState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(AHeadOfficeDialogState)

public:
    virtual void OnDeactivate();
};

class ALoadSaveStateWin : public ALoadSaveState
{
    TOSHI_DECLARE_CLASS(ALoadSaveStateWin)

public:
    ALoadSaveStateWin();

private:
    /* 0x8C */ unsigned char m_unk8C[0x48];

public:
    virtual void OnRemoval();

private:
    void HandleSelect();

public:
    static bool __stdcall OnSelectButton(ALoadSaveStateWin*, PGUIPushButton*, Toshi::TGUIActionEvent*);

public:
    static void __stdcall SaveAsText(bool saveAsText);
};

class ALostControllerState : public ARootState
{
    TOSHI_DECLARE_CLASS(ALostControllerState)

public:
    ALostControllerState();

private:
    /* 0x1C */ unsigned char m_unk1C[0x38];

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual bool OnUpdate(float deltaTime);
};

class AMailReadingState : public AGameState
{
    TOSHI_DECLARE_CLASS(AMailReadingState)

public:
    AMailReadingState();

private:
    /* 0x1C */ unsigned char m_unk1C[0xC8];

public:
    virtual void OnRemoval();

public:
    virtual bool OnUpdate(float deltaTime);

private:
    static bool __stdcall OnFolderRemoval(AMailReadingState* state, AParkEventSystem* system,
                                          AParkEventSystem::Folder* folder);
};

class AMessagePopupState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(AMessagePopupState)

public:
    struct ResponseEvent;

public:
    virtual void OnDeactivate();

private:
    /* 0x04 */ unsigned char m_unk04[0x44];
    /* 0x48 */ AMessagePopup* m_pPopup;

protected:
    void SetMessage(Toshi::TLString const&);

protected:
    void SetHeading(Toshi::TLString const&);

public:
    virtual ~AMessagePopupState();
};

class AEndGamePopupState : public AMessagePopupState
{
    TOSHI_DECLARE_CLASS(AEndGamePopupState)

public:
    virtual ~AEndGamePopupState();
};

class AMiniBalloonState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(AMiniBalloonState)

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual void OnRemoval();

public:
    AMiniBalloonState(AUnit* unit);
    virtual ~AMiniBalloonState();
};

class AParkManagerDialogState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(AParkManagerDialogState)

public:
    virtual ~AParkManagerDialogState();
};

class ATriggerPlaceState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ATriggerPlaceState)

public:
    ATriggerPlaceState();

private:
    /* 0x60 */ unsigned char m_unk60[0x6C];

public:
    virtual ~ATriggerPlaceState();
};

class ATurretControlState : public ASecurityCameraState
{
    TOSHI_DECLARE_CLASS(ATurretControlState)

public:
    ATurretControlState(AUnit* unit);
    virtual ~ATurretControlState();

private:
    /* 0x78C */ unsigned char m_unk78C[0xC];
    /* 0x798 */ int m_unk798;
};

class AUnitMaintenanceState : public AFollowState
{
    TOSHI_DECLARE_CLASS(AUnitMaintenanceState)

public:
    virtual void OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);
};

class AWallAddonPlacementState : public ABuildPlacementState
{
    TOSHI_DECLARE_CLASS(AWallAddonPlacementState)

public:
    virtual ~AWallAddonPlacementState();
};

#endif
