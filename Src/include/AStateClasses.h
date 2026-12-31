// AStateClasses (SimJP.exe): the game states. Only the class registration functions are decompiled so far; members and each
// direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef ASTATECLASSES_H
#define ASTATECLASSES_H
#include "AParkEventSystem.h"
#include "AHudElement.h"
#include "PGUIItemData.h"
#include "PProperties.h"
#include "ABuildPlacementState.h"
#include "ASecurityCameraState.h"
#include "AFrontEndState.h"
#include "AFrontEndDialogState.h"
#include "AFollowState.h"
#include "ARenderer.h"
#include "AMiniGameState.h"
#include "AGameState.h"
#include "ALoadSaveState.h"
#include "AScrollingState.h"
#include "AMessagePopupState.h"
#include "AModalDialogState.h"
#include "ARootState.h"
#include "PGUIPushButton.h"
#include "TGUIScreen.h"
#include "TListenerList.h"
#include "TObject.h"
#include "TNodeWrapper.h"
#include "AWallManager.h"

class AAreaTrigger;
class ATriggerManager;
class PGUIButton;

namespace Toshi
{
class TGUIActionEvent;
}

class PGUIPushButton;

namespace Toshi
{
class TLString;
class TFileSystem;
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

public:
    virtual void OnDeactivate();
private:
    /* 0x60 */ AUnit* m_pBalloon;                                                   // name: caller (constructor)
    /* 0x64 */ Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >* m_pWaypoints;         // name: caller (constructor)
    /* 0x68 */ AUnitStaff* m_pCurrentWaypoint;                                      // name: caller (AddCurrentWaypoint)
    /* 0x6C */ int m_unk6C;
    /* 0x70 */ Toshi::TVector3 m_vCurrentPosition;                                  // name: caller (SetCurrWaypointPos)
    /* 0x7C */ float m_fHeight;                                                     // name: caller (halfway between m_scfMinHeight and m_scfMaxHeight)
    /* 0x80 */ float m_fWaypointListDistance;                                       // name: caller (CalcWaypointListDist)
    /* 0x84 */ int m_iMaxWaypoints;                                                 // name: caller (IsValidWaypointPos)
    /* 0x88 */ float m_fMaxDistance;                                                // name: caller (BalloonRideTooFar)
    /* 0x8C */ Toshi::TListener<ABalloonWaypointState, ARenderer, ARenderer::PreRenderEvent> m_oPreRenderListener;
    static const float m_scfMaxHeight;
    static const float m_scfMinHeight;
    static const Toshi::TCString m_scoWaypointUnitName;

public:
    ABalloonWaypointState(AUnit& balloon, Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& waypoints);
    virtual ~ABalloonWaypointState();

private:
    void MoveWaypointInput(float, float);
    bool IsValidWaypointPos();
    void DeleteLastWaypoint();
    void AddCurrentWaypoint();
    AUnitStaff * CreateWaypointUnit() const;
    void UpdateContextButtons();
    bool BalloonRideTooFar();

private:
    void SetCurrWaypointPos(Toshi::TVector3 const &);
    float CalcWaypointListDist();
    float CalcTotalDist();
    bool TooCloseToExistingWaypoint();
    void SetWaypointValid(AUnit *, bool);
    void SetAllWaypointsVisible(bool);
};

class ABuildingCamState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(ABuildingCamState)

public:
    ABuildingCamState(AUnit* unit);
    virtual ~ABuildingCamState();

private:
    /* 0x780 */ int m_iCamera;                          // name: string "bld_camera" (GenerateLocatorName)
    /* 0x784 */ int m_iNumCameras;                      // name: caller (ProcessCommand)
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    void UpdateContextButtons();

private:
    Toshi::TCString GenerateLocatorName();
};

class __declspec(dllexport) ACreditsState : public ARootState
{
    TOSHI_DECLARE_CLASS(ACreditsState)

public:
    ACreditsState(const char* name = 0);
    virtual ~ACreditsState();
    virtual bool ShowSlide();

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const*, AInputMap*);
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

public:
    bool Load(char const *);
    void SetDialog();
    bool FindSlide(int number);

private:
    /* 0x48 */ PGUIDialog* m_pDialog;                   // name: caller (the constructor asks the GUI system for it)
    /* 0x4C */ PProperties m_oProperties;               // name: caller (Load reads the .ini file into it)
    /* 0x64 */ Toshi::TPCString m_unk64;
    /* 0x68 */ Toshi::TCString m_sBackground;           // name: caller (ShowSlide)
    /* 0x70 */ Toshi::TArray<Toshi::TLString> m_unk70;
    /* 0x80 */ float m_unk80;
    /* 0x84 */ float m_unk84;
    /* 0x88 */ int m_unk88;
    /* 0x8C */ int m_unk8C;
    /* 0x90 */ int m_unk90;
    enum
    {
        NUM_TITLES = 9,                                 // names: strings "Title%d" and "Person%d" (FindSlide)
        NUM_PERSONS = 11
    };
    /* 0x94 */ Toshi::TGUIWidget* m_apTitles[NUM_TITLES];
    /* 0xB8 */ Toshi::TGUIWidget* m_apPersons[NUM_PERSONS];

    static bool firstUpdate;
};

class ADemoState : public AGameState
{
    TOSHI_DECLARE_CLASS(ADemoState)

public:
    enum DEMOMODE { };

    ADemoState();
    ADemoState(DEMOMODE mode);

private:
    // What the camera does in one step of the demo, and for how long
    struct ADemoNode
    {
        /* 0x0 */ unsigned int m_uiActions;     // names: caller (OnUpdate)
        /* 0x4 */ float m_fDuration;
    };

    static const ADemoNode s_aDemoSteps[][3];

    /* 0x48 */ DEMOMODE m_eMode;                // names: caller (OnUpdate)
    /* 0x4C */ unsigned int m_uiActions;
    /* 0x50 */ float m_fTimeLeft;
    /* 0x54 */ int m_iStep;

public:
    virtual ~ADemoState();

public:
    bool IsFinished();
public:
    virtual void ProcessControllerLoss(Toshi::TInputDevice *);

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);
};

class AFrontEndDemoState : public AFrontEndState
{
    TOSHI_DECLARE_CLASS(AFrontEndDemoState)

public:
    AFrontEndDemoState();

private:
    /* 0x48 */ int m_iImage;                            // name: guess (index of sm_asImageNames)
    /* 0x4C */ float m_fDisplayedTime;                 // name: caller (ProcessCommand starts it again)

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual ~AFrontEndDemoState();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

private:
    static Toshi::TCString sm_asImageNames[];

private:
    static float sm_fDisplayTime;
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
    /* 0x4C */ const Toshi::TClass* m_unk4C;
public:
    virtual void OnInsertion();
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
    /* 0x48 */ AGameController** m_unk48;
public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();
};

class AGatePlacementState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AGatePlacementState)

public:
    virtual void OnDeactivate();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnActivate();

private:
    bool CanPlace(int x, int z, eWallDirEnum direction);

public:
    bool CanGateBePlacedBesideThisPost(AWallUnitNode*);

private:
    /* 0x60 */ AWallManager::WALLADDON_TYPE m_eAddonType;    // name: caller (PlaceGate)
    /* 0x64 */ Toshi::TVector3 m_oUnk64;
    /* 0x70 */ Toshi::TVector3 m_oUnk70;
    /* 0x7C */ unsigned int m_uiNumDecals;                // names: caller (destructor)
    /* 0x80 */ Toshi::TVector2* m_pRoadPoints;         // name: caller (MakeViewingVentRoad)
    /* 0x84 */ AWallUnitNode* m_pSelectedWall;            // name: caller (CanPlace)
    /* 0x88 */ Toshi::TTerrainDecal** m_ppDecals;
    /* 0x8C */ int m_iSquareX;                         // names: caller (OnUpdate)
    /* 0x90 */ int m_iSquareZ;
    /* 0x94 */ unsigned char m_unk94[0x10];
    /* 0xA4 */ Toshi::TVector3 m_oDirection;              // names: caller (ProcessCommand passes them to CreatePlacementCursor)
    /* 0xB0 */ Toshi::TVector3 m_oPosition;
    /* 0xBC */ bool m_bFlipped;                           // name: caller (PlaceGate)
    /* 0xBD */ bool m_unkBD;
    /* 0xBE */ bool m_bCanPlace;                          // name: caller (ProcessCommand)
    /* 0xC0 */ unsigned int m_uiNumRoadDecals;
    /* 0xC4 */ Toshi::TTerrainDecal** m_ppRoadDecals;

    void PlaceGate(Toshi::TVector3& position);
    void MakeViewingVentRoadPointCursors();
    void MakeSafariDepotRoadPointCursors();
    void CreatePlacementCursor(const Toshi::TVector3& position, const Toshi::TVector3& direction, bool valid);

public:
    AGatePlacementState(AWallManager::WALLADDON_TYPE type);
    virtual ~AGatePlacementState();
};

class ASaveItemData : public PGUIItemData                   // name: guess (ALoadSaveStateWin::OnRowChange)
{
public:
    ASaveItemData(const Toshi::TLString& name, int value)
        : PGUIItemData(1, 5), m_oName(name), m_iValue(value)
    {
    }
    virtual PGUIItemData* Clone() const { return new ASaveItemData(*this); }

    /* 0x18 */ Toshi::TLString m_oName;
    /* 0x1C */ int m_iValue;                    // the save header's value at 0x28; -1 for the new save game entry
};

class ALoadSaveStateWin : public ALoadSaveState
{
    TOSHI_DECLARE_CLASS(ALoadSaveStateWin)

public:
    virtual ~ALoadSaveStateWin();

public:
    ALoadSaveStateWin();
    ALoadSaveStateWin(unsigned int mode);

private:
    /* 0x8C */ Toshi::TListener<ALoadSaveStateWin, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oRowListener;   // name: caller (OnRowChange)
    /* 0xA0 */ Toshi::TListener<ALoadSaveStateWin, PGUIPushButton, Toshi::TGUIActionEvent> m_oSelectListener;  // name: caller (OnSelectButton)
    /* 0xB4 */ Toshi::TListener<ALoadSaveStateWin, PGUIPushButton, Toshi::TGUIActionEvent> m_oDeleteListener;  // name: caller (OnDeleteButton)
    /* 0xC8 */ int m_unkC8;
    /* 0xCC */ int m_unkCC;
    /* 0xD0 */ Toshi::TFileSystem* m_pFileSystem;          // name: caller (the constructor finds the "local" file system)

public:
    virtual void OnRemoval();

private:
    void HandleSelect();
    void DeleteGame();
    void UpdateHeaderInfo(const Toshi::TLString& name, ASaveHeader& header);

public:
    static bool __stdcall OnSelectButton(ALoadSaveStateWin*, PGUIPushButton*, Toshi::TGUIActionEvent*);

public:
    static void __stdcall SaveAsText(bool saveAsText);
    static bool __stdcall OnRowChange(ALoadSaveStateWin* state, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event);
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

protected:
    virtual int RefreshGameList();

private:
    virtual void UpdateInfoPanel(Toshi::TLString const &);

public:
    static bool __stdcall OnDeleteButton(ALoadSaveStateWin* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

private:
    void SaveGame();
    static bool m_bSaveAsText;
};

class ALostControllerState : public ARootState
{
    TOSHI_DECLARE_CLASS(ALostControllerState)

public:
    ALostControllerState();
    virtual ~ALostControllerState();

private:
    /* 0x48 */ PGUIDialog* m_pDialog;
    /* 0x4C */ Toshi::TGUIWidget* m_pHeading;                // names: strings "Heading", "Message"
    /* 0x50 */ Toshi::TGUIWidget* m_pMessage;

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual bool OnUpdate(float deltaTime);
public:
    virtual bool ProcessLostInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void Render();
};

class AParkEventSystem;
class AParkEvent;

namespace Toshi
{
class TGUIValueChangeEvent;
}

class PGUIListBox;
class PGUISliderBar;

// The list of mail folders on the screen. The class has no exported name; its functions are called by address.
class AMailFolderHudElement : public AWidgetHudElement      // name: guess (AMailReadingState finds it and listens to its list)
{
public:
    void f5b20e0(bool active);
    void f5b2390();

    /* 0x1C */ unsigned char m_unk1C[4];
    /* 0x20 */ PGUIListBox* m_pFolderList;                  // name: caller (AMailReadingState::OnActivate)
};

// An entry of the folder list
class AMailFolderItemData : public PGUIItemData             // name: guess (AMailReadingState::OnFolderChange)
{
public:
    /* 0x18 */ AParkEventSystem::Folder* m_pFolder;
};

class AMailReadingState : public AGameState
{
    TOSHI_DECLARE_CLASS(AMailReadingState)

public:
    AMailReadingState();
    virtual ~AMailReadingState();

private:
    static bool __stdcall OnGotoButton(AMailReadingState* state, PGUIButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnDeleteButton(AMailReadingState* state, PGUIButton* button, Toshi::TGUIActionEvent* event);

private:
    /* 0x48 */ AParkEventSystem::Folder* m_pFolder;      // name: caller (OnFolderChange)
    /* 0x4C */ AParkEvent* m_pEvent;                     // name: caller (OnParkEventRemoval)
    /* 0x50 */ AParkEvent* m_pPreviousEvent;             // name: caller (OnFolderChange takes it from the event)
    /* 0x54 */ Toshi::TListener<AMailReadingState, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oFolderChangeListener;
    /* 0x68 */ Toshi::TListener<AMailReadingState, AParkEventSystem, AParkEventSystem::Folder> m_oFolderRemovalListener;
    /* 0x7C */ Toshi::TListener<AMailReadingState, AParkEventSystem, AParkEvent> m_oEventRemovalListener;
    /* 0x90 */ Toshi::TListener<AMailReadingState, AParkEventSystem, AParkEvent> m_oEventArrivalListener;
    /* 0xA4 */ Toshi::TListener<AMailReadingState, PGUIButton, Toshi::TGUIActionEvent> m_oDeleteListener;
    /* 0xB8 */ Toshi::TListener<AMailReadingState, PGUIButton, Toshi::TGUIActionEvent> m_oGotoListener;
    /* 0xCC */ Toshi::TListener<AMailReadingState, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oScrollListener;
    /* 0xE0 */ AMailFolderHudElement* m_pFolderHudElement;

    static Toshi::TGUIWidget* m_pParkEventMessageMessage;
    static Toshi::TGUIWidget* m_pParkEventMessageMailCount;
    static Toshi::TGUIWidget* m_pParkEventMessageUrgency;
    static Toshi::TGUIWidget* m_pParkEventMessageSourceName;
    static Toshi::TGUIWidget* m_pParkEventMessageSourceTitle;
    static Toshi::TGUIWidget* m_pParkEventMessageWindow;
    static PGUISliderBar* m_pParkEventMessageScrollBar;
    static PGUIButton* m_pParkEventMessageDelete;
    static PGUIButton* m_pParkEventMessageGoto;

public:
    virtual void OnRemoval();

public:
    virtual bool OnUpdate(float deltaTime);

private:
    static bool __stdcall OnFolderRemoval(AMailReadingState* state, AParkEventSystem* system,
                                          AParkEventSystem::Folder* folder);
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    void UpdateMessage();

private:
    static bool __stdcall OnParkEventArrival(AMailReadingState *, AParkEventSystem *, AParkEvent *);

private:
    void PlayMessageVoice();
    static bool __stdcall OnFolderChange(AMailReadingState *, PGUIListBox *, Toshi::PGUIItemChangeEvent *);
    static bool __stdcall OnParkEventRemoval(AMailReadingState *, AParkEventSystem *, AParkEvent *);
    static bool __stdcall OnScrollBar(AMailReadingState *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    AParkEvent * FindItem(AParkEventSystem::Folder *, int);
};

class ARoadPoint;
class AUnitBuilding;
class AWallUnitNode;

class ADemolishState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ADemolishState)

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

private:
    void DeinitializeSelection();
    void DestroySelectedWallRegion();
    void DemolishBuildingRefund(AUnitBuilding* building);
    void DestroySelection(bool repeated);

public:
    static bool __stdcall OnDemolishBuilding(ADemolishState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event);
    static bool __stdcall OnDemolishWallAddon(ADemolishState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event);
    virtual ~ADemolishState();

private:
    AUnitBuilding* GetSelectedWallAddon();
    bool HasSelectedWallAddon();

    static Toshi::TListener<ADemolishState, AMessagePopupState, AMessagePopupState::ResponseEvent> sm_oPopupListener;

    /* 0x60 */ unsigned int m_uiSelectFlags;                // name: caller (OnInsertion)
    /* 0x64 */ AWallUnitNode* m_apSelectedWalls[4];         // name: caller (DeinitializeSelection)
    /* 0x74 */ ARoadPoint* m_pSelectedRoad;                 // name: caller (DeinitializeSelection)
    /* 0x78 */ int m_unk78;
    /* 0x7C */ int m_unk7C;
    /* 0x80 */ int m_unk80;
    /* 0x84 */ int m_unk84;
    /* 0x88 */ unsigned int m_uiFieldSizeX;                 // names: caller (constructor)
    /* 0x8C */ unsigned int m_uiFieldSizeZ;
    /* 0x90 */ unsigned int m_uiSelectedType;               // name: caller (DeinitializeSelection compares it with the terrain's UI flags)
    /* 0x94 */ bool m_bButtonReleased;                      // name: guess (cleared in ProcessInput)
    /* 0x98 */ int m_iWallBlockSize;                        // name: caller (constructor)
    /* 0x9C */ int m_iNumSelectedWalls;                     // name: caller (DeinitializeSelection)
    /* 0xA0 */ AUnitBuilding* m_pBuilding;                  // name: caller (OnDemolishBuilding)
    /* 0xA4 */ Toshi::TPCString m_unkA4;
    /* 0xA8 */ Toshi::TPCString m_unkA8;
    /* 0xAC */ Toshi::TPCString m_unkAC;
    /* 0xB0 */ Toshi::TPCString m_strTraits;                 // names: strings (constructor)
    /* 0xB4 */ Toshi::TPCString m_strBuildCost;
    /* 0xB8 */ Toshi::TPCString m_strTraits2;

public:
    ADemolishState(unsigned int selectFlags, bool maxHeight);

private:
    bool HasValidSelectedWall();
};

class AFrontEndMainMenuState : public AFrontEndDialogState
{
    TOSHI_DECLARE_CLASS(AFrontEndMainMenuState)

public:
    AFrontEndMainMenuState();
    virtual ~AFrontEndMainMenuState();

    static bool __stdcall OnNewGameAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnExercisesAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnMissionsAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnLoadGameAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnOptionsAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnSiteBAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnDinopediaAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnQuitAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnQuitResponse(AFrontEndMainMenuState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event);

private:
    static bool __stdcall OnRollover(AFrontEndMainMenuState* state, Toshi::TGUIScreen* screen, Toshi::TGUIRolloverEvent* event);
    static bool __stdcall OnFocusChange(AFrontEndMainMenuState* state, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event);

    static char* m_szOpenGateMovieName;

    /* 0x50 */ bool m_bMovieInitialized;         // name: caller (OnUpdate, OnRemoval)
    /* 0x54 */ PGUIDialog* m_pVersionDialog;
    /* 0x58 */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oNewGameListener;
    /* 0x6C */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oExercisesListener;
    /* 0x80 */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oMissionsListener;
    /* 0x94 */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oLoadGameListener;
    /* 0xA8 */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oOptionsListener;
    /* 0xBC */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oSiteBListener;
    /* 0xD0 */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oDinopediaListener;
    /* 0xE4 */ Toshi::TListener<AFrontEndMainMenuState, PGUIPushButton, Toshi::TGUIActionEvent> m_oQuitListener;
    /* 0xF8 */ Toshi::TListener<AFrontEndMainMenuState, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oQuitResponseListener;
    /* 0x10C */ Toshi::TGUIWidget* m_pItemSelected;
    /* 0x110 */ Toshi::TGUIWidget* m_pSiteBButton;
    /* 0x114 */ Toshi::TGUIWidget* m_pQuitButton;
    /* 0x118 */ Toshi::TGUIWidget* m_pMissionsButton;
    /* 0x11C */ Toshi::TListener<AFrontEndMainMenuState, Toshi::TGUIScreen, Toshi::TGUIRolloverEvent> m_oRolloverListener;
    /* 0x130 */ Toshi::TListener<AFrontEndMainMenuState, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusChangeListener;
    /* 0x144 */ float m_fDemoDelay;              // name: caller (OnUpdate)
    /* 0x148 */ float m_fIdleTime;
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
};

class AEndGamePopupState : public AMessagePopupState
{
    TOSHI_DECLARE_CLASS(AEndGamePopupState)

public:
    enum EndGameReason { };

    AEndGamePopupState(EndGameReason reason);
    virtual ~AEndGamePopupState();
    virtual void OnSelection(AGUICommands::eSimJPCommandEnum command);
};

class AMiniBalloonState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(AMiniBalloonState)

private:
    void ReturnToSelectedState();

    static const Toshi::TCString scm_sCameraAttachPoint;
    static float sm_fDefaultFOVScale;
    static float sm_fHorizontalViewBooundry;
    static float sm_fLowerViewBooundry;
    static float sm_fUpperViewBooundry;

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual void OnRemoval();

public:
    AMiniBalloonState(AUnit* unit);
    AMiniBalloonState(Toshi::TManagedPtr<AUnitProxy> unit);
    virtual ~AMiniBalloonState();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

private:
    virtual void SetState_TakePhoto();

private:
    virtual void ClearState_TakePhoto();
};

class AParkManagerDialogState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(AParkManagerDialogState)

public:
    AParkManagerDialogState(const char* dialogClass);
    virtual ~AParkManagerDialogState();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

protected:
    void SetDialog(const Toshi::TClass*);

protected:
    void ChangeDialog(int);
};

namespace Toshi { class TTerrainDecal; }

class ATriggerPlaceState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ATriggerPlaceState)

public:
    ATriggerPlaceState();

    enum PlaceState
    {
        PLACESTATE_VIEW,        // name: caller (SetState_View)
        PLACESTATE_PLACE        // name: caller (SetState_Place)
    };
    enum { NUM_POINTS = 5 };

private:
    /* 0x60 */ bool m_unk60;
    /* 0x64 */ PlaceState m_eState;
    /* 0x68 */ ATriggerManager* m_pTriggerManager;
    /* 0x6C */ int m_iNumPoints;
    /* 0x70 */ AAreaTrigger* m_pTrigger;                             // the one that is being placed
    /* 0x74 */ int m_iTriggerIndex;
    /* 0x78 */ Toshi::TVector2 m_aoPoints[NUM_POINTS];
    /* 0xA0 */ Toshi::TVector2 m_oCursor;                            // name: caller (ProcessCommand_Placing)
    /* 0xA8 */ Toshi::TTerrainDecal* m_apDecals[NUM_POINTS];         // name: caller (DestroyDecal)
    /* 0xBC */ int m_unkBC;
    /* 0xC0 */ AAreaTrigger* m_pViewedTrigger;
    /* 0xC4 */ int m_iViewedIndex;
    /* 0xC8 */ bool m_bRedraw;                                       // name: caller (Render)

    bool ProcessCommand_Viewing(AGUICommands::eSimJPCommandEnum command);
    bool ProcessCommand_Placing(AGUICommands::eSimJPCommandEnum command);
    void SetState_View();
    void SetState_Place();
    void SetHUDMessage(PlaceState state, int index);
    void PlaceDecal(const Toshi::TVector3& position, const int& index);
    void DestroyDecal(const int& index);
    AAreaTrigger* GetNextTrigger();
    AAreaTrigger* GetPrevTrigger();

public:
    virtual ~ATriggerPlaceState();
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

public:
    virtual void Render();

private:
    void RenderViewedTrigger();
    void RenderPlacingTrigger();
};

class ATurretControlState : public ASecurityCameraState
{
    TOSHI_DECLARE_CLASS(ATurretControlState)

public:
    ATurretControlState(AUnit* unit);
    ATurretControlState(Toshi::TManagedPtr<AUnitProxy> unit);
    virtual ~ATurretControlState();

private:
    /* 0x798 */ int m_unk798;
    /* 0x79C */ ALocator* m_pCameraLocator;         // name: caller (AttachScopeCamera)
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

public:
    virtual void OnDeactivate();

protected:
    virtual bool ProcessInput_View(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool OnGUIPaint(Toshi::TGUIScreen *, Toshi::TGUIScreenPaintEvent *);

protected:
    virtual void AttachScopeCamera();
};

class AUnitMaintenanceState : public AFollowState
{
    TOSHI_DECLARE_CLASS(AUnitMaintenanceState)

public:
    AUnitMaintenanceState(Toshi::TManagedPtr<AUnitProxy> unit);
    virtual ~AUnitMaintenanceState();

private:
    static bool __stdcall OnDemolishResponse(AUnitMaintenanceState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event);

    /* 0x68 */ int m_unk68;
    /* 0x6C */ AGameDialog* m_pDialog;                   // name: caller (OnRemoval)
    /* 0x70 */ Toshi::TListener<AUnitMaintenanceState, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oDemolishListener;    // name: caller (ProcessCommand)

public:
    virtual void OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();
};

class AWallAddonPlacementState : public ABuildPlacementState
{
    TOSHI_DECLARE_CLASS(AWallAddonPlacementState)

public:
    AWallAddonPlacementState(AWallManager::WALLADDON_TYPE type, const char* modelName);
    virtual ~AWallAddonPlacementState();
protected:
    virtual AUnitBuilding * PlaceThing(bool &);

protected:
    virtual bool DeterminePosition(Toshi::TVector3 const &);

protected:
    virtual void CalculateBlockFlags();

protected:
    virtual bool LoadTraits();

protected:
    virtual void RotateThing(int);

private:
    /* 0x140 */ AWallManager::WALLADDON_TYPE m_eAddonType;   // names: caller (PlaceThing)
    /* 0x144 */ bool m_bFlipped;                             // name: caller (RotateThing)
    /* 0x148 */ AWallUnitNode* m_pWall;
    /* 0x14C */ Toshi::TVector3 m_oCentreOffset;             // names: strings "CentreOffset", "NumWallPoints", "PosX", "PosY" (LoadTraits)
    /* 0x158 */ int m_aiWallPointX[6];
    /* 0x170 */ int m_aiWallPointY[6];
    /* 0x188 */ int m_iNumWallPoints;
};

#endif
