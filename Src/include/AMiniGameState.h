// AMiniGameState (SimJP.exe): base state of the photo, shooting and driving mini-games.
#ifndef AMINIGAMESTATE_H
#define AMINIGAMESTATE_H
#include "AFeatureLock.h"
#include "AShootingUnitComponent.h"
#include "AHudElement.h"
#include "AGUIRenderClasses.h"
#include "AUnitSelectionHudElement.h"
#include "AGameState.h"
#include "TVector.h"
#include "TManagedPtr.h"
#include "AUnit.h"
#include "AParam.h"
#include "AParams.h"

namespace Toshi { class TGUIScreen; class TGUIScreenPaintEvent; class TCString; class TLocalisedString; }

class ALocator;
class APhotoAlbum;

// Holds one use of a localised text, as Toshi::TLString does. The class is not exported: name invented (from its destructor 0x54bd80,
// which counts the use back and deletes the text after the last one; TakePhoto has one too).
class ATextReference
{
public:
    ATextReference() : m_pText(0) {}
    ~ATextReference();

private:
    /* 0x00 */ Toshi::TLocalisedString* m_pText;
};

class AMiniGameStatsHudElement : public AWidgetHudElement
{
public:
    AMiniGameStatsHudElement();
    virtual ~AMiniGameStatsHudElement() {}

    void f5ae5e0(float deltaTime);
    void f5b0740(bool show);                // the fuel gauge
    void f5b0e00(float unk);
    void f5b0980(bool show);                // the passengers
    void f5b0a10(bool show);                // the number of items
    void f5b0a50(Toshi::TGUITextureSection* icon, int count, int maxCount);

    /* 0x1C */ unsigned char m_unk1C[0x54];
};

using Toshi::TClass;
using Toshi::TObject;

// The arrow that points at the target of the mission
class AMiniGameArrow : public AGUIRenderModel                // name: guess
{
private:
    /* 0x104 */ int m_unk104;
    /* 0x108 */ int m_unk108;

public:
    // turns the arrow to the position
    void f54b910(const Toshi::TVector3& unk1, const Toshi::TVector3& unk2, const Toshi::TVector3& position);
};

class AMiniGameMouseHudElement : public AWidgetHudElement
{
public:
    enum Button
    {
    };

    TOSHI_DECLARE_CLASS(AMiniGameMouseHudElement)

public:
    virtual ~AMiniGameMouseHudElement();

public:
    /* 0x1C */ Toshi::TGUIWidget* m_apContexts[2];     // names: string (LeftButtonContext, RightButtonContext)

public:
    AMiniGameMouseHudElement();
public:
    virtual bool Init();

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);

public:
    void SetContextCommand(Button button, AGUICommands::eSimJPCommandEnum command);
};
class ARadarHudElement : public AWidgetHudElement
{
public:
    ARadarHudElement();
    virtual ~ARadarHudElement();

    class Target
    {
    public:
        void f5b5a50(unsigned int flags);
    };

    int f5b5ab0();                          // AMiniRgrAttackState::OnInsertion takes two flags with it
    Target* f5b5ac0(unsigned int uid);

    /* 0x1C */ unsigned char m_unk1C[0x110];
};
class AScoreHudElement : public AWidgetHudElement
{
public:
    AScoreHudElement();
    virtual ~AScoreHudElement() {}

    /* 0x1C */ int m_unk1C;
};
class AMiniGameMsgHudElement : public AWidgetHudElement
{
    TOSHI_DECLARE_CLASS(AMiniGameMsgHudElement)

public:
    /* 0x1C */ bool m_bMessageChanged;                   // name: caller (SetLocalisedMessage and ClearMessage set it)
    /* 0x20 */ Toshi::TGUIWidget* m_apMessageLabels[4];    // name: caller (SetLocalisedMessage)
    /* 0x30 */ float m_fHideDelay;

public:
    AMiniGameMsgHudElement();
    virtual ~AMiniGameMsgHudElement();
public:
    virtual bool Init();

public:
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents);

protected:
    virtual void Imp_UpdateAesthetics(float);

    // virtual functions in the original vtable order
public:
    virtual void SetLocalisedMessage(Toshi::TLString const &, int);
    virtual void ClearMessage();
    virtual void SetHideDelay(float delay);
};

namespace Toshi
{
class TGUIRectangle;
class TGUITextureSection;
}
class AUnitStaff;
class AScopeCamera;
class AMiniGameFollowCamera;
class AFreeCamera;

class AUnitProxy;

class AMiniGameState : public AGameState
{
    TOSHI_DECLARE_CLASS(AMiniGameState)

public:
    enum UnitShotPosition
    {
    };

public:
    struct MiniGameEvent
    {
        int m_iType;                        // 1 when the mini game has ended (AMission::OnMiniGameEvent)
    };

public:
    // name: from the SetState_ and ClearState_ functions
    enum State
    {
        STATE_NONE,
        STATE_SHOOT,
        STATE_CAMERA,
        STATE_USER_DRIVE_VEHICLE,
        STATE_START_GAME,
        STATE_END_GAME,
        STATE_VIEW,
        STATE_TAKE_PHOTO
    };
    enum CameraType { };
    class Target;
    // A unit near the player.
    class ProxUnit
    {
    public:
        AUnit* GetUnit() const
        {
            return m_oProxy.Get() == 0 ? 0 : m_oProxy.Get()->m_pUnit;
        }

        /* 0x00 */ Toshi::TManagedPtr<AUnitProxy> m_oProxy;
        /* 0x04 */ float m_fDistance;                         // name: caller (AddTarget)
    };
protected:
    Target* GetCurrentTarget();
public:

    AMiniGameState();
protected:
    __declspec(dllexport) AMiniGameStatsHudElement* GetMiniGameStatsHud()
    {
        return &m_oStatsHud;
    }
    __declspec(dllexport) AMiniGameMouseHudElement* GetMouseContextHud()
    {
        return &m_oMouseHud;
    }
    __declspec(dllexport) ARadarHudElement* GetRadarHud()
    {
        return &m_oRadarHud;
    }
    __declspec(dllexport) ATimeLeftHudElement* GetTimeLeftHud()
    {
        return &m_oTimeLeftHud;
    }
    __declspec(dllexport) AScoreHudElement* GetScoreHud()
    {
        return &m_oScoreHud;
    }
    AMiniGameMsgHudElement* GetMessageHUD();
    __declspec(dllexport) void EnableTargettingRectical(bool enable)
    {
        m_bTargettingRectical = enable;
    }
    void RemoveTarget(const Toshi::TManagedPtr<AUnitProxy>& proxy);

private:
    Target* FindTarget(AUnit* unit) const;

protected:
    __declspec(dllexport) void SetScopeZoomScale(float scale)
    {
        m_fScopeZoomScale = scale;
    }
    void SetExtraBulletsLeft(int bullets);
    int GetBulletsPerMag() const;
    int GetExtraBulletsLeft() const;
    int GetBulletsLeftInMag() const;
    bool IsBulletLoaded() const;
    void SetExtraBulletsLeft(AShootingUnitComponent::Weapon weapon, int bullets);
    int GetBulletsPerMag(AShootingUnitComponent::Weapon weapon) const;
    int GetTotalBulletsLeft() const;
    __declspec(dllexport) int GetTotalBulletsLeft(AShootingUnitComponent::Weapon weapon) const
    {
        return (m_abBulletLoaded[weapon] ? 1 : 0) + m_aiBulletsLeftInMag[weapon] + m_aiExtraBulletsLeft[weapon];
    }
    int GetExtraBulletsLeft(AShootingUnitComponent::Weapon weapon) const;
    int GetBulletsLeftInMag(AShootingUnitComponent::Weapon weapon) const;
    void ClearChamber(AShootingUnitComponent::Weapon weapon);
    bool IsBulletLoaded(AShootingUnitComponent::Weapon weapon) const;
    __declspec(dllexport) bool IsScenario() const
    {
        return m_bScenario;
    }
    __declspec(dllexport) State GetState() const
    {
        return m_eState;
    }
    void EnableWeaponSelection(AShootingUnitComponent::Weapon weapon, bool enable);
    void SetEndTime(float time);
    float GetEndTime() const;
    void SetScore(int score);
    int GetScore() const;
public:
    __declspec(dllexport) void EnableDinoPhotoScores(bool enable)
    {
        m_bDinoPhotoScores = enable;
    }
    __declspec(dllexport) bool IsShooting()
    {
        return m_eState == 1;
    }
    __declspec(dllexport) bool IsTakingPhoto()
    {
        return m_eState == 7;
    }
    void RemoveGenericDestinationTarget();
    AUnit* GetOwner() const;
    AUnitStaff* GetVehicle() const;
    static bool __stdcall GetScreenBBox(AUnit* unit, Toshi::TGUIRectangle& rect);
    static bool __stdcall GetScreenBBox(const Toshi::TManagedPtr<AUnitProxy>& unit, Toshi::TGUIRectangle& rect);
    static float __stdcall GetUnitCollisionRadius(AUnit* unit);
protected:
    __declspec(dllexport) bool IsCapturingPhoto()
    {
        return m_unk734 > 0.0f;
    }
    AScopeCamera* GetScopeCamera() const;
    AMiniGameFollowCamera* GetFollowCamera() const;
    void SetCameraType(CameraType type);
    float GetCurTime() const;
    void SetTimeLeft(float time);
    void SetArrowTargetCurrTarget();
private:
    void SetBulletsLeftInMag(int bullets);
protected:
    bool IsHintMessageShowing() const;
    Target* FindPrevNearestTarget(Target* target) const;
    Target* FindNextNearestTarget(Target* target) const;
    void SetOtherTargetDrawDist(float distance);
    void SetCurrTargetDrawDist(float distance);
    int NumTargets() const;
    float GetProxRange() const;
    void SetProxRange(float range);
    AUnit* GetShootAimUnit();
    void SetFollowCameraAngle_Vertical(const float& angle);
    void SetFollowCameraAngle_Horizontal(const float& angle);
    bool IsScopeZoomedIn() const;
    void SetScopeZoomLevel(float level, bool animate, bool unk);
    void SetState(State state);

private:
    void Initialise();
    static bool __stdcall OnGUIPaintHandler(AMiniGameState* state, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);

protected:
    float GetScopeZoomLevel() const;
    void SetArrowTargetNone();

private:
    Target* FindDistTarget(Target* target, bool next) const;

protected:
    static const char* sm_cazAimCursorTextureNames[];
    static const char* sm_cazZoomScopeTextureNames[];
    static const char* sm_cazArrowTextureNames[];
    static const char* sm_caScopeOverlayTextureNames[];
    static const Toshi::TCString sm_coHighlightRecticalTextureName;
    static const Toshi::TCString sm_coBlankTexture;

    /* 0x48 */ float m_fFollowAngleHorizontal;
    /* 0x4C */ float m_fFollowAngleVertical;
    /* 0x50 */ float m_unk50;                   // name: unknown; AMiniRgrAttackState::SetCameraPos sets it with the two angles
    /* 0x54 */ bool m_unk54;
    /* 0x55 */ bool m_bShowScore;                      // names: caller (ShowHudElements)
    /* 0x56 */ bool m_bShowTimeLeft;
    /* 0x57 */ bool m_bShowRadar;
    /* 0x58 */ bool m_bShowMouse;
    /* 0x59 */ bool m_bShowStats;
    /* 0x5A */ bool m_bUnk5A;
    /* 0x5B */ bool m_bLoadGameAllowed;                // names: caller (OnRemoval gives the features back)
    /* 0x5C */ bool m_bSaveGameAllowed;
    /* 0x5D */ AFeatureLock m_oFeatureLock;
    /* 0x65 */ unsigned char m_unk65[3];
    /* 0x68 */ Toshi::TManagedPtr<AUnitProxy> m_pOwner;
    /* 0x6C */ CameraType m_eCameraType;               // names: caller (SetCameraType)
    /* 0x70 */ CameraType m_ePreviousCameraType;
    /* 0x74 */ State m_eState;
    /* 0x78 */ bool m_bScenario;
    /* 0x79 */ unsigned char m_unk79[0x3];
    /* 0x7C */ int m_iScore;
    /* 0x80 */ float m_fEndTime;
    /* 0x84 */ float m_fHintTime;
    /* 0x88 */ ATextReference m_oUnk88;
    /* 0x8C */ AShootingUnitComponent::Weapon m_eWeapon;
    /* 0x90 */ int m_unk90;
    /* 0x94 */ int m_aiBulletsPerMag[6];
    /* 0xAC */ int m_aiExtraBulletsLeft[6];
    /* 0xC4 */ int m_aiBulletsLeftInMag[6];
    /* 0xDC */ bool m_abBulletLoaded[6];
    /* 0xE2 */ unsigned char m_unkE2[0x2];
    /* 0xE4 */ int m_unkE4;
    /* 0xE8 */ int m_unkE8;
    /* 0xEC */ float m_unkEC;
    /* 0xF0 */ float m_unkF0;
    /* 0xF4 */ float m_unkF4;
    /* 0xF8 */ unsigned char m_unkF8[0x4];
    /* 0xFC */ bool m_unkFC;
    /* 0xFD */ unsigned char m_unkFD[0x3];
    /* 0x100 */ float m_fScopeZoomLevel;
    /* 0x104 */ Toshi::TCString m_sScopeLocatorName;            // names: caller (SetScopeCameraAttachPoint)
    /* 0x10C */ Toshi::TManagedPtr<AUnitProxy> m_oScopeUnit;
    /* 0x110 */ ALocator* m_pScopeLocator;
    /* 0x114 */ bool m_unk114;
    /* 0x115 */ unsigned char m_unk115[0x7];
    /* 0x11C */ float m_fReloadStartTime;                       // names: guess (ReloadWeapon)
    /* 0x120 */ float m_fReloadEndTime;
    /* 0x124 */ float m_fRecoilStartTime;                       // names: guess (ShootWeapon)
    /* 0x128 */ float m_fRecoilEndTime;
    /* 0x12C */ unsigned char m_unk12C[0x4];
    /* 0x130 */ int m_unk130;                                   // back to 0 with every miss
    /* 0x134 */ int m_iMissesInARow;
    /* 0x138 */ int m_unk138;                                   // back to 0 with every hit
    /* 0x13C */ int m_iHitsInARow;
    /* 0x140 */ Toshi::TVector3 m_oUnk140;                       // both for the arrow (UpdateArrow)
    /* 0x14C */ Toshi::TVector3 m_oUnk14C;
    /* 0x158 */ int m_iTargetFrame;           // name: caller (UpdateTargets drops the targets of an earlier frame)
    /* 0x15C */ Toshi::TArray<ProxUnit> m_aProxUnits;    // name: from GetProxList
    /* 0x16C */ unsigned char m_unk16C[0xC];
    /* 0x178 */ float m_fProxRange;
    /* 0x17C */ Toshi::TArray<Target> m_aTargetPool;          // name: caller (Initialise puts them all into the list of free ones)
    /* 0x18C */ Toshi::TNodeList<Target> m_oTargets;
    /* 0x19C */ Toshi::TNodeList<Target> m_oFreeTargets;     // name: caller (NewTargetPtr, DeleteTargetFromList)
    /* 0x1AC */ Toshi::TManagedPtr<AUnitProxy> m_oCurrentTargetUnit;
    /* 0x1B0 */ Target* m_pCurrentTarget;     // name: from GetCurrentTarget
    /* 0x1B4 */ float m_fCurrTargetDrawDist;
    /* 0x1B8 */ float m_fOtherTargetDrawDist;
    /* 0x1BC */ Toshi::TManagedPtr<AUnitProxy> m_pShootAim;
    /* 0x1C0 */ UnitShotPosition m_eShotPosition;         // name: from GetShotInfo
    /* 0x1C4 */ Toshi::TVector3 m_oShotPosition;
    /* 0x1D0 */ float m_unk1D0;
    /* 0x1D4 */ int m_iArrowTarget;
    /* 0x1D8 */ Toshi::TVector3 m_oArrowTargetPos;
    /* 0x1E4 */ Toshi::TManagedPtr<AUnitProxy> m_oArrowTargetUnit;
    /* 0x1E8 */ AMiniGameArrow m_oArrow;                     // name: guess (UpdateArrow)
    /* 0x2F4 */ AMiniGameStatsHudElement m_oStatsHud;
    /* 0x364 */ AScoreHudElement m_oScoreHud;
    /* 0x384 */ ATimeLeftHudElement m_oTimeLeftHud;
    /* 0x3AC */ ARadarHudElement m_oRadarHud;
    /* 0x4D8 */ AMiniGameMouseHudElement m_oMouseHud;
    /* 0x4FC */ AUnitSelectionHudElement m_oUnitSelectionHud;
    /* 0x570 */ AMiniGameMsgHudElement m_oMessageHud;
    /* 0x5A4 */ AMiniGameMsgHudElement m_aPhotoHuds[4];   // name: guess (SetState_TakePhoto hides them)
    /* 0x674 */ bool m_bTargettingRectical;
    /* 0x675 */ unsigned char m_unk675;
    /* 0x676 */ unsigned char m_unk676[0x2];
    /* 0x678 */ float m_unk678;
    /* 0x67C */ float m_unk67C;
    /* 0x680 */ float m_unk680;
    // names: the static arrays that Initialise loads them from
    /* 0x684 */ Toshi::TGUITextureSection* m_apAimCursors[13];
    /* 0x6B8 */ Toshi::TGUITextureSection* m_apArrows[4];
    /* 0x6C8 */ Toshi::TGUITextureSection* m_apZoomScopes[8];
    /* 0x6E8 */ Toshi::TGUITextureSection* m_apScopeOverlays[12];
    /* 0x718 */ float m_unk718;
    /* 0x71C */ float m_unk71C;
    /* 0x720 */ unsigned char m_unk720;
    /* 0x721 */ unsigned char m_unk721[0x3];
    /* 0x724 */ APhotoAlbum* m_pPhotoAlbum;
    /* 0x728 */ unsigned char m_unk728;
    /* 0x729 */ unsigned char m_unk729[0x3];
    /* 0x72C */ Toshi::TGUITextureSection* m_pHighlightRectical;
    /* 0x730 */ Toshi::TGUITextureSection* m_pBlankTexture;
    /* 0x734 */ float m_unk734;
    /* 0x738 */ unsigned char m_unk738;
    /* 0x739 */ unsigned char m_unk739;
    /* 0x73A */ unsigned char m_unk73A;
    /* 0x73B */ unsigned char m_unk73B;
    /* 0x73C */ float m_unk73C;
    /* 0x740 */ float m_unk740;
    /* 0x744 */ float m_unk744;
    /* 0x748 */ Toshi::TManagedPtr<AUnitProxy> m_oGenericTarget;
    /* 0x74C */ Toshi::TListener<AMiniGameState, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintListener;
    /* 0x760 */ Toshi::TEmitter<AMiniGameState, MiniGameEvent> m_oMiniGameEmitter;
    /* 0x76C */ float m_fScopeZoomScale;
    /* 0x770 */ bool m_bGenericDestinationTarget;
    /* 0x771 */ unsigned char m_unk771;
    /* 0x772 */ unsigned char m_unk772;
    /* 0x773 */ unsigned char m_unk773[0x1];
    /* 0x774 */ float m_unk774;
    /* 0x778 */ float m_unk778;
    /* 0x77C */ bool m_bDinoPhotoScores;

protected:
    void SetArrowTargetPos(const Toshi::TVector3& position);

public:
    Toshi::TEmitter<AMiniGameState, MiniGameEvent>& GetMiniGameEvent();

protected:
    AShootingUnitComponent::Weapon GetWeapon() const;

private:
    AFreeCamera* GetFreeCamera() const;
    void SetBulletsLeftInMag(AShootingUnitComponent::Weapon weapon, int bullets);

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual void OnRemoval();

public:
    virtual void OnInsertion();


public:
    AMiniGameState(AUnit* unit);
    AMiniGameState(Toshi::TManagedPtr<AUnitProxy> unit);
    virtual ~AMiniGameState();


public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

    // virtual functions in the original vtable order
public:
    virtual AParam SetMiniGameParam(Toshi::TCString const&, AParams const&, AParams&);
protected:
    virtual void SetIsScenario(bool);
    virtual void HideHudElements();
    virtual void ShowHudElements();
    virtual void SetState_Shoot();
    virtual void ClearState_Shoot();
    virtual void SetState_UserDriveVehicle();
    virtual void ClearState_UserDriveVehicle();
    virtual void SetState_Camera();
    virtual void ClearState_Camera();
    virtual void SetState_StartGame();
    virtual void ClearState_StartGame();
    virtual void SetState_EndGame();
    virtual void ClearState_EndGame();
    virtual void SetState_View();
    virtual void ClearState_View();
    virtual void SetState_TakePhoto();
    virtual void ClearState_TakePhoto();
    virtual bool ProcessInput_Shoot(Toshi::TInputInterface::InputEvent const*, AInputMap*);
    virtual bool ProcessInput_UserDriveVehicle(Toshi::TInputInterface::InputEvent const*, AInputMap*);
    virtual bool ProcessInput_View(Toshi::TInputInterface::InputEvent const*, AInputMap*);
    virtual bool ProcessInput_TakePhoto(Toshi::TInputInterface::InputEvent const*, AInputMap*);
    virtual void BonusScore(int);
    virtual void ScorePenalty(int);
    virtual void BonusTime(float);
    virtual void TimePenalty(float);
    virtual void SetWeapon(AShootingUnitComponent::Weapon);
    virtual void UpdateRadar();
    virtual ARadarHudElement::Target* AddUnitToRadar(AUnit*);
    virtual void ScopeZoomToggle();
    virtual bool ShootWeapon();
    virtual void LoadNextRound();
    virtual void ReloadWeapon();
    virtual bool ShotTarget(AUnit*, Toshi::TVector3 const&, UnitShotPosition);
    virtual bool ShowShootAimHud(AUnit*);
    virtual bool CanShootUnit(AUnit*) const;
    virtual void Imp_UpdateTargets();
    virtual void SetCurrentTarget(Toshi::TManagedPtr<AUnitProxy> const&);
    virtual void SetCurrentTarget(Target*);
    virtual bool IsValidTarget(AUnit*) const;
    virtual void TakePhoto();
    virtual void ShowHintMessage(Toshi::TLString const&, float);
    virtual void UpdateHintMessage(float);
    virtual void HideHintMessage();
    virtual bool OnGUIPaint(Toshi::TGUIScreen*, Toshi::TGUIScreenPaintEvent*);
private:
    virtual bool Imp_SetState(State);
    virtual bool Imp_ClearState(State);

protected:
    Target * FindNextTarget(Target *) const;
    Target * FindPrevTarget(Target *) const;

protected:
    void UpdateArrow();
    void ResetMoneyPaidHUD();
    void UpdateMoneyPaidHUD(float deltaTime);

private:
    void InitTargetFromUnitProxy(Target &, Toshi::TManagedPtr<AUnitProxy> const &);
    void UpdateTarget(Target *);
    Target * NewTargetPtr();
    void DeleteTargetFromList(Target *);

protected:
    Toshi::TArray<ProxUnit> & GetProxList();
    void AddProxUnitsToRadar();
    void AddValidTargetsToRadar();
    Target * AddTarget(ProxUnit &);
    Target * AddTarget(AUnit *);
    Target * AddTarget(Toshi::TManagedPtr<AUnitProxy> const &);
    void AddAllProxTargets();
    Target * NearestTarget() const;
private:
    void PlayShootingVoiceOver(AUnit* unit, UnitShotPosition shotPosition);

protected:
    // names: guess (ShootWeapon has the miss at four places)
    void CountHit()
    {
        m_iMissesInARow = 0;
        m_iHitsInARow++;
        m_unk138 = 0;
    }
    void CountMiss()
    {
        m_iHitsInARow = 0;
        m_iMissesInARow++;
        m_unk130 = 0;
    }
    UnitShotPosition GetShotInfo(Toshi::TVector3 &) const;
    void SetArrowTargetUnit(Toshi::TManagedPtr<AUnitProxy> const &);

public:
    void SetGenericDestinationTarget(Toshi::TManagedPtr<AUnitProxy> const &);

private:
    void UpdateTargets();

protected:
    void UpdatePhotosLeftMessage();

private:
    void SetShootAimHudVisible(bool);

public:
    static void __stdcall GetUnitCollisionCentre(AUnit *, Toshi::TVector3 &);

public:
    void EnableFadeIn();

protected:
    void SetScopeCameraAttachPoint(AUnit *, Toshi::TCString const &, bool);
    void UpdateCameraSettings();

private:
    void SetWaitToShoot(float);

private:
    bool ClipArrowTargetPos(Toshi::TVector2& position, const Toshi::TVector2& centre, const Toshi::TVector2& start, const Toshi::TVector2& end);

protected:
    Target* NextVisibleTarget(Target*) const;

protected:
    Target* PrevVisibleTarget(Target*) const;

public:
    protected:
    Toshi::TVector2 TransformMouseInput_MoveScopeCamera(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap) const;
    Toshi::TVector2 TransformStickInput_MoveScopeCamera(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap) const;
    void DoScopeCameraMove(const Toshi::TVector2& movement, AScopeCamera& camera, bool stick);
    void DoScopeCameraZoom(float amount, AScopeCamera& camera);

protected:
    float GetTimeLeft() const;
};

class AMiniGameState::Target : public AMiniGameState::ProxUnit, public Toshi::TNodeList<AMiniGameState::Target>::TNode
{
public:
    virtual ~Target() {}

    void f54be70(const ProxUnit& proxUnit);
    void f54bed0();

    /* 0x18 */ int m_iType;                               // name: caller (UpdateTarget)
    /* 0x1C */ int m_iFrame;                              // name: caller (UpdateTargets)
    /* 0x20 */ bool m_bCurrent;                           // name: caller (SetCurrentTarget)
    /* 0x24 */ int m_iVisible;                            // name: caller (PrevVisibleTarget)
    /* 0x28 */ int m_unk28;                               // the pool's elements are 0x2C bytes apart
};

#endif
