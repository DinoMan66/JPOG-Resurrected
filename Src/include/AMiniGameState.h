// AMiniGameState (SimJP.exe): base state of the photo, shooting and driving mini-games.
#ifndef AMINIGAMESTATE_H
#define AMINIGAMESTATE_H
#include "TVector.h"
#include "TManagedPtr.h"
#include "AUnit.h"

class AMiniGameStatsHudElement { public: unsigned char m_unk00[0x70]; };
using Toshi::TClass;
using Toshi::TObject;

class AMiniGameMouseHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMiniGameMouseHudElement)

public:
    /* 0x04 */ unsigned char m_unk04[0x94];

public:
    AMiniGameMouseHudElement();
};
class ARadarHudElement { public: unsigned char m_unk00[0x12C]; };
class ATimeLeftHudElement { public: unsigned char m_unk00[0x28]; };
class AScoreHudElement { public: unsigned char m_unk00[0x20]; };
class AMiniGameMsgHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMiniGameMsgHudElement)

public:
    /* 0x04 */ unsigned char m_unk04[0x2C];
    /* 0x30 */ float m_fHideDelay;
    /* 0x34 */ unsigned char m_unk34[0x3C];

public:
    AMiniGameMsgHudElement();
    virtual void SetHideDelay(float delay);
};

class AShootingUnitComponent
{
public:
    enum Weapon { };
};

namespace Toshi
{
class TGUIRectangle;
}
class AUnitStaff;
class AScopeCamera;
class AMiniGameFollowCamera;
class AFreeCamera;

class AUnitProxy;

class AMiniGameState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMiniGameState)

public:
    enum UnitShotPosition
    {
    };

public:
    struct MiniGameEvent { };

public:
    enum State { };
    enum CameraType { };
    class Target;

    AMiniGameState();
protected:
    AMiniGameStatsHudElement* GetMiniGameStatsHud();
    AMiniGameMouseHudElement* GetMouseContextHud();
    ARadarHudElement* GetRadarHud();
    ATimeLeftHudElement* GetTimeLeftHud();
    AScoreHudElement* GetScoreHud();
    AMiniGameMsgHudElement* GetMessageHUD();
    void EnableTargettingRectical(bool enable);
    void RemoveTarget(const Toshi::TManagedPtr<AUnitProxy>& proxy);

private:
    Target* FindTarget(AUnit* unit) const;

protected:
    void SetScopeZoomScale(float scale);
    void SetExtraBulletsLeft(int bullets);
    int GetBulletsPerMag() const;
    int GetExtraBulletsLeft() const;
    int GetBulletsLeftInMag() const;
    bool IsBulletLoaded() const;
    void SetExtraBulletsLeft(AShootingUnitComponent::Weapon weapon, int bullets);
    int GetBulletsPerMag(AShootingUnitComponent::Weapon weapon) const;
    int GetTotalBulletsLeft() const;
    int GetTotalBulletsLeft(AShootingUnitComponent::Weapon weapon) const;
    int GetExtraBulletsLeft(AShootingUnitComponent::Weapon weapon) const;
    int GetBulletsLeftInMag(AShootingUnitComponent::Weapon weapon) const;
    void ClearChamber(AShootingUnitComponent::Weapon weapon);
    bool IsBulletLoaded(AShootingUnitComponent::Weapon weapon) const;
    bool IsScenario() const;
    State GetState() const;
    virtual void SetWeapon(AShootingUnitComponent::Weapon weapon);
    void EnableWeaponSelection(AShootingUnitComponent::Weapon weapon, bool enable);
    virtual void TimePenalty(float time);
    virtual void BonusTime(float time);
    void SetEndTime(float time);
    float GetEndTime() const;
    virtual void ScorePenalty(int score);
    virtual void BonusScore(int score);
    void SetScore(int score);
    int GetScore() const;
    virtual void ClearState_View();
    virtual void ClearState_EndGame();
    virtual void ClearState_StartGame();
    virtual void SetState_StartGame();
    virtual void ClearState_Camera();
    virtual void SetIsScenario(bool scenario);
public:
    void EnableDinoPhotoScores(bool enable);
    bool IsShooting();
    bool IsTakingPhoto();
    void RemoveGenericDestinationTarget();
    AUnit* GetOwner() const;
    AUnitStaff* GetVehicle() const;
    static bool __stdcall GetScreenBBox(AUnit* unit, Toshi::TGUIRectangle& rect);
    static bool __stdcall GetScreenBBox(const Toshi::TManagedPtr<AUnitProxy>& unit, Toshi::TGUIRectangle& rect);
protected:
    bool IsCapturingPhoto();
    AScopeCamera* GetScopeCamera() const;
    AMiniGameFollowCamera* GetFollowCamera() const;
    void SetCameraType(CameraType type);
    float GetCurTime() const;
    void SetTimeLeft(float time);
    void SetArrowTargetCurrTarget();
    virtual void SetState_View();
    virtual void SetState_EndGame();
    virtual void SetState_Camera();
    void SetBulletsLeftInMag(int bullets);
    bool IsHintMessageShowing() const;
    virtual bool IsValidTarget(AUnit* unit) const;
    Target* FindPrevNearestTarget(Target* target) const;
    Target* FindNextNearestTarget(Target* target) const;
    virtual void Imp_UpdateTargets();
    void SetOtherTargetDrawDist(float distance);
    void SetCurrTargetDrawDist(float distance);
    int NumTargets() const;
    float GetProxRange() const;
    void SetProxRange(float range);
    virtual bool ShowShootAimHud(AUnit* unit);
    AUnit* GetShootAimUnit();
    void SetFollowCameraAngle_Vertical(const float& angle);
    void SetFollowCameraAngle_Horizontal(const float& angle);
    bool IsScopeZoomedIn() const;
    float GetScopeZoomLevel() const;
    void SetArrowTargetNone();

private:
    Target* FindDistTarget(Target* target, bool next) const;

    /* 0x04 */ unsigned char m_unk04[0x44];
    /* 0x48 */ float m_fFollowAngleHorizontal;
    /* 0x4C */ float m_fFollowAngleVertical;
    /* 0x50 */ unsigned char m_unk50[0x18];
    /* 0x68 */ AUnitProxy* m_pOwner;
    /* 0x6C */ unsigned char m_unk6C[0x8];
    /* 0x74 */ State m_eState;
    /* 0x78 */ bool m_bScenario;
    /* 0x79 */ unsigned char m_unk79[0x3];
    /* 0x7C */ int m_iScore;
    /* 0x80 */ float m_fEndTime;
    /* 0x84 */ float m_fHintTime;
    /* 0x88 */ unsigned char m_unk88[0x4];
    /* 0x8C */ AShootingUnitComponent::Weapon m_eWeapon;
    /* 0x90 */ unsigned char m_unk90[0x4];
    /* 0x94 */ int m_aiBulletsPerMag[6];
    /* 0xAC */ int m_aiExtraBulletsLeft[6];
    /* 0xC4 */ int m_aiBulletsLeftInMag[6];
    /* 0xDC */ bool m_abBulletLoaded[6];
    /* 0xE2 */ unsigned char m_unkE2[0x1E];
    /* 0x100 */ float m_fScopeZoomLevel;
    /* 0x104 */ unsigned char m_unk104[0x74];
    /* 0x178 */ float m_fProxRange;
    /* 0x17C */ unsigned char m_unk17C[0x1C];
    /* 0x198 */ int m_iNumTargets;
    /* 0x19C */ unsigned char m_unk19C[0x18];
    /* 0x1B4 */ float m_fCurrTargetDrawDist;
    /* 0x1B8 */ float m_fOtherTargetDrawDist;
    /* 0x1BC */ AUnitProxy* m_pShootAim;
    /* 0x1C0 */ unsigned char m_unk1C0[0x14];
    /* 0x1D4 */ int m_iArrowTarget;
    /* 0x1D8 */ Toshi::TVector3 m_oArrowTargetPos;
    /* 0x1E4 */ unsigned char m_unk1E4[0x110];
    /* 0x2F4 */ AMiniGameStatsHudElement m_oStatsHud;
    /* 0x364 */ AScoreHudElement m_oScoreHud;
    /* 0x384 */ ATimeLeftHudElement m_oTimeLeftHud;
    /* 0x3AC */ ARadarHudElement m_oRadarHud;
    /* 0x4D8 */ AMiniGameMouseHudElement m_oMouseHud;
    /* 0x570 */ AMiniGameMsgHudElement m_oMessageHud;
    /* 0x5E0 */ unsigned char m_unk5E0[0x94];
    /* 0x674 */ bool m_bTargettingRectical;
    /* 0x675 */ unsigned char m_unk675[0xBF];
    /* 0x734 */ float m_unk734;
    /* 0x738 */ unsigned char m_unk738[0x28];
    /* 0x760 */ Toshi::TEmitter<AMiniGameState, MiniGameEvent> m_oMiniGameEmitter;
    /* 0x76C */ float m_fScopeZoomScale;
    /* 0x770 */ bool m_bGenericDestinationTarget;
    /* 0x771 */ unsigned char m_unk771[0xB];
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

protected:
    virtual void ClearState_UserDriveVehicle();

public:
    AMiniGameState(AUnit* unit);
    virtual ~AMiniGameState();

protected:
    virtual void ClearState_TakePhoto();
};

class AMiniGameState::Target
{
public:
    /* 0x00 */ unsigned char m_unk00[0x1C];
    /* 0x1C */ int m_unk1C;
};

#endif
