// AMiniRgrAttackState (SimJP.exe): the mini game of attacking from the helicopter.
#ifndef AMINIRGRATTACKSTATE_H
#define AMINIRGRATTACKSTATE_H
#include "AMiniGameState.h"
#include "ARenderer.h"
#include "ACameraMove.h"
#include "ACameraMoveStatus.h"
#include "AUnitHelicopterCommon.h"
#include "TObject.h"
#include "TVector.h"
#include "THashMap.h"
#include "AAnimParticleLibrary.h"

class BlendInOutTransition;
class BlendTransition;

class AUnitHelicopterCommon;

using Toshi::TClass;
using Toshi::TObject;

// The element that shows the modes of the helicopter. The class is not named anywhere: name guess.
class AModeHudElement : public AWidgetHudElement
{
public:
    AModeHudElement();
    void f5ae5e0(float deltaTime);
    void f5af390(int mode, bool enabled);
    void f5afa20();
    void f5afa30(bool visible);
    void f5afa60(int mode);
    void f5af2d0(int mode, const Toshi::TLString& name, Toshi::TGUITextureSection* icon, bool unk, AGUICommands::eSimJPCommandEnum command);

    // One line of the list; what f5af2d0 is given
    struct Entry                                                // name: guess
    {
        /* 0x00 */ int m_unk00;
        /* 0x04 */ int m_unk04;
        /* 0x08 */ Toshi::TLString m_oName;
        /* 0x0C */ int m_unk0C;
        /* 0x10 */ int m_unk10;
    };

    /* 0x1C */ unsigned char m_unk1C[0x70];
    /* 0x8C */ Entry m_aEntries[8];
};

class AMiniRgrAttackState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(AMiniRgrAttackState)

public:
    AMiniRgrAttackState(AUnit* unit);
    virtual ~AMiniRgrAttackState();

private:
    static bool __stdcall OnCopterMiniGameEventHandler(AMiniRgrAttackState* state, AUnitHelicopterCommon* copter, AUnitHelicopterCommon::MiniGameEvent* event);
    static bool __stdcall OnCameraUpdateHandler(AMiniRgrAttackState* state, ACameraMove::DynamicCameraTransition* transition, ACameraMove::DynamicCameraUpdateEvent* event);
    static bool __stdcall OnPreRenderEventHandler(AMiniRgrAttackState* state, ARenderer* renderer, ARenderer::PreRenderEvent* event);

private:
    void StopCameraMove();

protected:
    void SetSedateFlags(unsigned int flags);
    void SetRetireFlags(unsigned int flags);

public:
    enum Mode
    {
    };
    enum { NUM_MODES = 11 };
    enum { NUM_TEXTURES = 7 };          // OnInsertion loads this many
    enum CameraPosition
    {
        CAMERA_POSITION_MOVING = 5,         // name: caller (StartCameraMove)
        NUM_CAMERA_POSITIONS
    };
    enum Texture { };
    enum LureType { };

    // What UpdateMusterTarget copies for the type of the dinosaur; name: guess
    typedef Toshi::TVector3 MusterSetting;

private:
    AUnitHelicopterCommon::ItemType GetItemType(Mode mode) const;
    int NumPossibleTargets() const;
    void UpdateMusterTarget(AUnit* unit);
    void UpdateVaccinateMessage();

private:
    /* 0x780 */ float m_unk780;
    /* 0x784 */ AAnimParticleLibrary::AAnimParticleSetting* m_pBloodSetting;       // name: caller (CreateBloodParticles)
    /* 0x788 */ bool m_unk788;
    /* 0x789 */ unsigned char m_unk789[3];
    /* 0x78C */ Mode m_unk78C;
    /* 0x790 */ Mode m_eMode;
    /* 0x794 */ Mode m_eLastShootMode;           // name: caller (StartShootMode)
    /* 0x798 */ Mode m_eLastUtilMode;            // name: caller (StartUtilMode)
    /* 0x79C */ unsigned char m_unk79C;
    /* 0x79D */ bool m_abModeAvailable[NUM_MODES];   // name: caller (SetModeEnable)
    /* 0x7A8 */ bool m_abModeEnabled[NUM_MODES];     // name: caller (SetModeEnable)
    /* 0x7B3 */ unsigned char m_unk7B3;
    /* 0x7B4 */ bool m_unk7B4;
    /* 0x7B5 */ unsigned char m_unk7B5[0x3];
    /* 0x7B8 */ AModeHudElement m_oModeHud;
    /* 0x8E4 */ State m_eStateAfterMove;         // name: from SetStateWithCameraMove
    /* 0x8E8 */ unsigned char m_unk8E8;
    /* 0x8E9 */ bool m_bHasMusterSetting;      // name: guess (UpdateMusterTarget: found in m_oMusterSettings)
    /* 0x8EA */ unsigned char m_unk8EA[0x2];
    /* 0x8EC */ MusterSetting m_oMusterSetting;               // name: guess (UpdateMusterTarget)
    /* 0x8F8 */ THashMap<MusterSetting> m_oMusterSettings;    // by dinosaur type name; name: guess (UpdateMusterTarget)
    /* 0x904 */ ACameraMove::Camera* m_pRescueCamera;      // name: caller (OnInsertion sets it from the locator of the rescue)
    /* 0x908 */ CameraPosition m_eCameraPosition;
    /* 0x90C */ CameraPosition m_eViewPosition;     // name: caller (OnCameraUpdate)
    /* 0x910 */ int m_unk910;
    /* 0x914 */ ACameraMoveStatus* m_pCameraMove;
    /* 0x918 */ ACameraMove::StaticCameraTransition* m_pStartTransition;     // names: caller (StartCameraMove fills both cameras)
    /* 0x91C */ ACameraMove::DynamicCameraTransition* m_pEndTransition;
    /* 0x920 */ ACameraMove::Transition* m_apTransitions[NUM_CAMERA_POSITIONS][NUM_CAMERA_POSITIONS];     // from one position to another
    /* 0x9B0 */ bool m_unk9B0;
    /* 0x9B1 */ unsigned char m_unk9B1[0x3];
    /* 0x9B4 */ AAnimatableObject* m_unk9B4;
    /* 0x9B8 */ unsigned char m_unk9B8[0xC];
    /* 0x9C4 */ Toshi::TVector3 m_oTargetPos;
    /* 0x9D0 */ float m_unk9D0;
    /* 0x9D4 */ AUnit* m_unk9D4;
    /* 0x9D8 */ float m_unk9D8;
    /* 0x9DC */ float m_unk9DC;
    /* 0x9E0 */ int m_unk9E0;
    /* 0x9E4 */ int m_unk9E4;
    /* 0x9E8 */ unsigned int m_uiRetireFlags;
    /* 0x9EC */ unsigned int m_uiSedateFlags;
    /* 0x9F0 */ bool m_unk9F0;                   // the hint message stays locked
    /* 0x9F4 */ const Toshi::TClass* m_unk9F4;
    /* 0x9F8 */ const Toshi::TClass* m_unk9F8;
    /* 0x9FC */ Toshi::TListener<AMiniRgrAttackState, ARenderer, ARenderer::PreRenderEvent> m_oPreRenderListener;
    /* 0xA10 */ Toshi::TListener<AMiniRgrAttackState, ACameraMove::DynamicCameraTransition, ACameraMove::DynamicCameraUpdateEvent> m_oCameraUpdateListener;
    /* 0xA24 */ Toshi::TListener<AMiniRgrAttackState, AUnitHelicopterCommon, AUnitHelicopterCommon::MiniGameEvent> m_oCopterListener;    // name: caller (OnRemoval)
    /* 0xA38 */ Toshi::TGUITextureSection* m_apTextures[NUM_TEXTURES];

    static const Texture m_aeItemCountIcon[];

protected:
    bool IsPossibleTarget(AUnit* unit, Mode mode) const;

private:
    static bool IsShootMode(AMiniRgrAttackState::Mode mode);
    static bool IsUtilMode(AMiniRgrAttackState::Mode mode);
    void GetTargetPos(Toshi::TVector3& position);
    bool IsCameraMoveRunning() const;

protected:
    virtual void ClearState_UserDriveVehicle();

public:
    virtual void OnDeactivate();

public:
    AUnitHelicopterCommon* GetCopter() const;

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

public:
    virtual void OnActivate();

protected:
    virtual AParam SetMiniGameParam(Toshi::TCString const &, AParams const &, AParams &);

protected:
    virtual void SetIsScenario(bool);

protected:
    virtual void HideHudElements();

protected:
    virtual void ShowHudElements();

protected:
    virtual void SetState_Shoot();

protected:
    virtual void ClearState_Shoot();

protected:
    virtual void SetState_UserDriveVehicle();

public:
    virtual bool ProcessInput_Shoot(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessInput_UserDriveVehicle(Toshi::TInputInterface::InputEvent const *, AInputMap *);

protected:
    virtual void SetWeapon(AShootingUnitComponent::Weapon);

protected:
    virtual void UpdateRadar();

protected:
    virtual ARadarHudElement::Target * AddUnitToRadar(AUnit *);

protected:
    virtual bool ShootWeapon();

protected:
    virtual void LoadNextRound();

protected:
    virtual void ReloadWeapon();

protected:
    virtual bool ShotTarget(AUnit *, Toshi::TVector3 const &, AMiniGameState::UnitShotPosition);

protected:
    virtual bool ShowShootAimHud(AUnit *);

protected:
    virtual bool CanShootUnit(AUnit *) const;

protected:
    virtual void Imp_UpdateTargets();

protected:
    virtual bool IsValidTarget(AUnit *) const;

private:
    virtual void ShowHintMessage(Toshi::TLString const &, float);

private:
    virtual void HideHintMessage();

    // virtual functions in the original vtable order
private:
    virtual bool OnPreRenderEvent(ARenderer*, ARenderer::PreRenderEvent*);
    virtual bool OnCameraUpdate(ACameraMove::DynamicCameraTransition*, ACameraMove::DynamicCameraUpdateEvent*);
    virtual bool OnCopterMiniGameEvent(AUnitHelicopterCommon*, AUnitHelicopterCommon::MiniGameEvent*);

private:
    void StartCameraMove(CameraPosition);
    void UpdateCamera(ACameraMove::Camera &, CameraPosition);

private:
    static bool __stdcall IsValidMode(Mode);
    static const Mode sm_ceModeOrder[NUM_MODES];
    static const AGUICommands::eSimJPCommandEnum sm_ceModeCommand[NUM_MODES];
    static const int m_scaModeName[NUM_MODES];
    static const Toshi::TCString m_scaModeTextureName[NUM_MODES];
    static const Toshi::TCString m_aoTextureName[NUM_TEXTURES];
    static const Toshi::TCString m_scoScopeLocatorName;
    static const Toshi::TCString ms_oRescueAnimLocator;
    static const Toshi::TCString ms_oLockOnAnimLocator;
    static const Toshi::TCString ms_coUtilModeTargetFilename;
    static const ANamedAnimation ms_oBehindToShooterAnim;
    static const ANamedAnimation ms_oAboveToRescueVisitorAnim;

protected:
    void UpdateContextButtons();
    void SetMode(Mode, AMiniGameState::State, CameraPosition);

private:
    void ShowOutOfItemMsg(AUnitHelicopterCommon::ItemType);
    static const int m_aeOutOfItemMsg[];

protected:
    void SetModeEnable(Mode, bool);

private:
    void StartShootMode();
    void StartUtilMode();
    void UpdateModeHudElement();
    void DropLure(LureType);
    void CheckUpgrades();
    bool IsAnyShootModeEnabled();
    bool IsAnyUtilModeEnabled();
    void SetUtilModeTargetEnable(bool);
    void SetStateWithCameraMove(AMiniGameState::State, CameraPosition);
    void SetCameraPos(CameraPosition position);
    void UpdateItemCount();

protected:
    AMiniRgrAttackState::Mode GetNextMode(int direction, bool (__stdcall* filter)(Mode)) const;

public:
    static const float ms_cfPosAboveVertAngle;
    static const float ms_cfPosBehindVertAngle;

public:
    // name: guess (SetIsScenario)
    void SetModeAvailable(int mode, bool available)
    {
        m_abModeEnabled[mode] = available;
        m_abModeAvailable[mode] = available;
    }

private:
    void CreateBloodParticles(const Toshi::TVector3&, const Toshi::TVector3&);
};

#endif
