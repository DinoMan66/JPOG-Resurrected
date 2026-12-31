// AParkManager (SimJP.exe): owner of the park's managers and of the game state.
#ifndef APARKMANAGER_H
#define APARKMANAGER_H
#include "TArray.h"
#include "AActualStaffControllerList.h"
#include "TTask.h"
#include "AServiceTarget.h"
#include "AUnit.h"
#include "AMessagePopupState.h"

class AActualStaffController;
class AAmbientSoundManager;
class AAwardManager;
class AAdvisorSystem;
class AAutosaveManager;
class ABuildingAnimationSystem;
class AAccessorCollection;
class APopupHudElement;
class ACorporateInfo;
class ADNAManager;
class AEnvironmentManager;
class AFossilHuntManager;
class ALensFlareGroupParticles;
class AMiniGameController;
class AMinimap;
class AParkEventSystem;
class AParkInfo;
class AParkStatistics;
#include "AParkTime.h"

class AResearchManager;
class APhotoAlbum;
class APlayerInfo;
class ARoadNetwork;
class ASafariNetworkManager;
class AScriptMoveManager;
class ASecurityManager;
class ASimJPTerrain;
class ASteerInteractionManager;
class ASteerManager;
class ATerrainSelection;
class ATreeManager;
class ATriggerManager;
class AWallManager;
class AWeatherManager;
class AFloatHudElement;

class ARangerControllerList : public AActualStaffControllerList
{
public:
    // The ranger vehicle upgrades, in the order of their save names (ms_coUpgradeName). Enumerator names are taken from those strings.
    enum Upgrade
    {
        UPGRADE_HEALING_COMPOUND,
        UPGRADE_ENHANCED_ENGINE,
        UPGRADE_HEAVY_DUTY_BATTERY,
        UPGRADE_GYRO_STABILISER,
        UPGRADE_SPRAY_SYSTEM,
        UPGRADE_RETIRE,
        UPGRADE_HEAL,
        UPGRADE_LURE,
        UPGRADE_AUTO_PILOT,
        NUM_UPGRADES
    };

    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool HaveUpgrade(Upgrade upgrade) const
    {
        return m_abHaveUpgrade[upgrade];
    }
    void AddServiceTargetWithDialog(AServiceTarget* target);
    bool IsBadWeather() const;
    void ShowBadWeatherDialog(Toshi::TEmitter<AMessagePopupState, AMessagePopupState::ResponseEvent>** emitter);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();

protected:
    virtual float CalculatePriorityModifier(AActualStaffController* controller, AUnit* unit) const;

protected:
    // overloads: the compiler lays these out in reverse, so the one for a unit is slot 9 as in the original
    virtual int CalculateBasePriority(const AServiceTarget* target) const;
    virtual int CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const;

public:
    ARangerControllerList();
    virtual ~ARangerControllerList();

private:
    /* 0x28 */ bool m_bLureDropEnabled;
public:
    /* 0x29 */ bool m_abHaveUpgrade[NUM_UPGRADES]; // read directly by the dinosaur orders
private:

    static const char* ms_coUpgradeName[NUM_UPGRADES];

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* p);

public:
    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;
public:
    virtual void StaffAdded();

public:
    virtual void StaffRemoved();

protected:
    virtual bool AssignStaffTask(AUnit &, AServiceTarget *);

protected:
    virtual AUnit * CreateNewStaffAux(AActualStaffController *);

public:

public:
    void SetUpgrade(ARangerControllerList::Upgrade upgrade, bool enable);
};

class ACleanerControllerList : public AActualStaffControllerList
{
private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();

public:
    ACleanerControllerList();
    virtual ~ACleanerControllerList();

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* p);

public:
    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;
protected:
    virtual int CalculateBasePriority(AServiceTarget const *) const;

protected:
    virtual int CalculateBasePriority(AUnit const *, AServiceTarget::TargetType) const;

protected:
    virtual float CalculatePriorityModifier(AActualStaffController *, AUnit *) const;

protected:
    virtual bool AssignStaffTask(AUnit &, AServiceTarget *);

protected:
    virtual AUnit * CreateNewStaffAux(AActualStaffController *);
};

class AParkManager : public Toshi::TTask
{
    friend class AFatalityHudElement;
    friend class ADefaultState;
    friend class AGameController;
    friend class AHeadOfficeGameEventDialog;
    TOSHI_DECLARE_CLASS(AParkManager)

public:
    class ParkStateEvent;

    // TTask's virtual functions
    virtual bool OnCreate();
    virtual bool OnUpdate(float deltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

protected:
    virtual void OnDestroy();

public:

public:
    enum ParkState { };

    class ParkStateEvent
    {
    public:
        ParkStateEvent(ParkState oldState, ParkState state) : m_eOldState(oldState), m_eState(state) {}

        /* 0x00 */ ParkState m_eOldState;          // name: caller (SetParkState)
        /* 0x04 */ ParkState m_eState;             // name: caller (AParkStatusHudElement::OnStateChange)
    };
    bool SetParkState(ParkState state);
    void StopParkEmergencySiren();

    AParkManager();
public:
    virtual ~AParkManager();
    void SetRecievedVisitorWarning();
    bool HasRecievedVisitorWarning();
    // In-class inline: the original never calls it out of line (AParkTime::Serialise reads the flag directly).
    __declspec(dllexport) bool SaveAsMission()
    {
        return m_bSaveAsMission;
    }
    void SetIsNewGame(bool newGame);
    bool IsNewGame();
    static bool __stdcall DoesParkManagerExist();
    static const float GAMEWEEKS_TO_ACTUALSECONDS;
    static const float GAMEMONTHS_TO_ACTUALSECONDS;
    static const float OO_GAMEYEARS_TO_ACTUALSECONDS;
    __declspec(dllexport) static AParkManager* __stdcall GetParkManager()
    {
        return s_pThisObject;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AParkInfo* __stdcall GetParkInfo()
    {
        return m_pParkInfo;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static APlayerInfo* __stdcall GetPlayerInfo()
    {
        return m_pPlayerInfo;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ACorporateInfo* __stdcall GetCorporateInfo()
    {
        return m_pCorporateInfo;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AParkTime* __stdcall GetParkTime()
    {
        return m_pParkTime;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ALensFlareGroupParticles* __stdcall GetGroupFlares()
    {
        return m_pGroupLensFlares;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AScriptMoveManager* __stdcall GetScriptMoveManager()
    {
        return m_pScriptMoveManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AMiniGameController* __stdcall GetMiniGameController()
    {
        return m_pMiniGameController;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AAmbientSoundManager* __stdcall GetAmbientSoundManager()
    {
        return m_pAmbSoundManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ATriggerManager* __stdcall GetTriggerManager()
    {
        return m_pTriggerManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static APhotoAlbum* __stdcall GetPhotoAlbum()
    {
        return m_pPhotoAlbum;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AEnvironmentManager* __stdcall GetEnvironmentManager()
    {
        return m_pEnvironManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ASteerInteractionManager* __stdcall GetSteerInteractionManager()
    {
        return m_pSteerInteractionManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AParkStatistics* __stdcall GetParkStats()
    {
        return m_pParkStats;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ASecurityManager* __stdcall GetSecurityManager()
    {
        return m_pSecurityManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AMinimap* __stdcall GetMiniMap()
    {
        return m_pMiniMap;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ASafariNetworkManager* __stdcall GetSafariNetworkManager()
    {
        return m_pSafariNetworkManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ABuildingAnimationSystem* __stdcall GetBuildingAnimSys()
    {
        return m_pBuildingAnimSys;
    }
    // In-class inline: the original never calls it out of line (AFossilHuntGroundSet::Serialise reads the pointer directly).
    __declspec(dllexport) static AFossilHuntManager* __stdcall GetFossilHuntManager()
    {
        return m_pFossilHuntManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AAwardManager* __stdcall GetAwardManager()
    {
        return m_pAwardManager;
    }
    // In-class inline: the original never calls it out of line (AUpgradeAccessor::CallAccessGet reads the pointer directly).
    __declspec(dllexport) static AResearchManager* __stdcall GetResearchManager()
    {
        return m_pResearchManager;
    }
    // In-class inline: the original never calls it out of line (AMission::RemoveAllMailMessages reads the pointer directly).
    __declspec(dllexport) static AParkEventSystem* __stdcall GetParkEventSystem()
    {
        return m_pParkEventSystem;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ADNAManager* __stdcall GetDNAManager()
    {
        return m_pDNAManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AWeatherManager* __stdcall GetWeatherManager()
    {
        return m_pWeatherManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ATreeManager* __stdcall GetTreeManager()
    {
        return m_pTreeManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AWallManager* __stdcall GetWallManager()
    {
        return m_pWallManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ASimJPTerrain* __stdcall GetTerrain()
    {
        return m_pSimJPTerrain;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ASteerManager* __stdcall GetSteerManager()
    {
        return m_pSteerManager;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ATerrainSelection* __stdcall GetTerrainSelection()
    {
        return m_pTerrainSelection;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static AUnitSelection* __stdcall GetUnitSelection()
    {
        return m_pUnitSelection;
    }
    // In-class inline: the original never calls it out of line (its callers read the pointer directly).
    __declspec(dllexport) static ARoadNetwork* __stdcall GetRoadNetwork()
    {
        return m_pRoadNetwork;
    }
    // Inline in the original: AVisitorInterface::AddAttachment reads the flag without a call.
    __declspec(dllexport) bool IsTimeCritical() const
    {
        return m_bTimeCritical;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetTimeCritical(bool critical)
    {
        m_bTimeCritical = critical;
    }
    // In-class inline: the original never calls it out of line (AMission::FadeOutAndRespawnJeep).
    __declspec(dllexport) bool IsPaused() const
    {
        return m_iPauseCount > 0;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) float GetBuildingFlattenHeight()
    {
        return m_fBuildingFlattenHeight;
    }
    float GetGameTimeScale();
    bool IsDrawCollisionBoxesEnabled() const;
    void ToggleCollisionBoxes();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AFloatHudElement* GetFloatHudElement()
    {
        return m_pFloatHudElement;
    }
    void SetSaveAsMission(bool save);
    ARangerControllerList* GetRangerControllerList();
    ACleanerControllerList* GetCleanerControllerList();
    AActualStaffControllerList* GetStaffControllerList(int type);
    ParkState GetToggleParkOpenClosedState();
public:
    ParkState GetToggleParkEmergencyState();
public:
    bool ToggleParkEmergencyMode();
    bool GetToggleParkEmergencyInfo(Toshi::TLString& heading, Toshi::TLString& message, Toshi::TLString& hint);
    bool ToggleParkOpenClosed();
    static void __stdcall SafePause(bool pause);
    ParkState GetParkState() const;
private:
    void CreateInitialStaff();
    void CreateDebugIslaNubla();

private:

    /* 0x24 */ bool m_bDrawCollisionBoxes;
    /* 0x25 */ bool m_bTimeCritical;
    /* 0x26 */ unsigned char m_unk26[2];
    /* 0x28 */ float m_fGameTimeScale;
    /* 0x2C */ float m_fBuildingFlattenHeight;
    /* 0x30 */ int m_iPauseCount;
    /* 0x34 */ ParkState m_eParkState;
    /* 0x38 */ Toshi::TArray<AActualStaffControllerList*> m_oStaffControllerLists;
    // Elements of the HUD that OnDestroy takes away
    /* 0x48 */ AHudElement* m_unk48;
    /* 0x4C */ AHudElement* m_unk4C;
    /* 0x50 */ AHudElement* m_unk50;
    /* 0x54 */ AHudElement* m_unk54;
    /* 0x58 */ AHudElement* m_unk58;
    /* 0x5C */ AHudElement* m_unk5C;
    /* 0x60 */ AHudElement* m_unk60;
    /* 0x64 */ AHudElement* m_unk64;
    /* 0x68 */ AHudElement* m_unk68;
    /* 0x6C */ AHudElement* m_unk6C;
    /* 0x70 */ AFloatHudElement* m_pFloatHudElement;
    /* 0x74 */ APopupHudElement* m_pFenceBreakPopup;     // names: caller (Trigger...Popup)
    /* 0x78 */ APopupHudElement* m_pDinoRampagePopup;
    /* 0x7C */ APopupHudElement* m_pTornadoPopup;
    /* 0x80 */ int m_iEmergencySiren;
    /* 0x84 */ bool m_bPlayedOpenMovie;          // name: string "PlayedOpenMovie"
    /* 0x85 */ bool m_bNewGame;
    /* 0x86 */ bool m_unk86;
    /* 0x87 */ bool m_bSaveAsMission;
    /* 0x88 */ bool m_bRecievedVisitorWarning;
    /* 0x89 */ unsigned char m_unk89[0x3];
    /* 0x8C */ Toshi::TEmitter<AParkManager, ParkStateEvent> m_oParkStateEmitter;

    static AParkManager* s_pThisObject;

public:
    // name: guess (AGameDialog::GenerateAccessorCollection asks before it uses the park)
    static bool IsCreated()
    {
        return s_pThisObject != 0;
    }

private:
    static AParkInfo* m_pParkInfo;
    void PlayEmergencyVO();
    static APlayerInfo* m_pPlayerInfo;
    static ACorporateInfo* m_pCorporateInfo;
    static AParkTime* m_pParkTime;
    static ALensFlareGroupParticles* m_pGroupLensFlares;
    static AScriptMoveManager* m_pScriptMoveManager;
    static AMiniGameController* m_pMiniGameController;
    static AAmbientSoundManager* m_pAmbSoundManager;
    static ATriggerManager* m_pTriggerManager;
    static APhotoAlbum* m_pPhotoAlbum;
    static AEnvironmentManager* m_pEnvironManager;
    static ASteerInteractionManager* m_pSteerInteractionManager;
    static AParkStatistics* m_pParkStats;
    static ASecurityManager* m_pSecurityManager;
    static AMinimap* m_pMiniMap;
    static ASafariNetworkManager* m_pSafariNetworkManager;
    static ABuildingAnimationSystem* m_pBuildingAnimSys;
    static AFossilHuntManager* m_pFossilHuntManager;
    static AAwardManager* m_pAwardManager;
    static AResearchManager* m_pResearchManager;
    static AAdvisorSystem* m_pAdvisorSystem;
    static AAutosaveManager* m_pAutosaveManager;
    static AParkEventSystem* m_pParkEventSystem;
    static ADNAManager* m_pDNAManager;
    static AWeatherManager* m_pWeatherManager;
    static ATreeManager* m_pTreeManager;
    static AWallManager* m_pWallManager;
    static ASimJPTerrain* m_pSimJPTerrain;
    static ASteerManager* m_pSteerManager;
    static ATerrainSelection* m_pTerrainSelection;
    static AUnitSelection* m_pUnitSelection;
    static ARoadNetwork* m_pRoadNetwork;

public:
    bool IsEmergencyMode();

public:
    Toshi::TEmitter<AParkManager, ParkStateEvent>& GetParkStateEmitter();

public:
    void TriggerFenceBreakPopup();
    void TriggerDinoRampagePopup();
    void TriggerTornadoPopup();

private:
    void CreateInitialVisitors();

public:
    void FillAccessorCollection(AAccessorCollection &);

public:
    void Pause(bool);

public:
    Toshi::TLString GetParkStateDescriptionLabel(ParkState);
    Toshi::TLString GetParkStateActionLabel(ParkState);
    void ClearUIFlags(unsigned int, unsigned int, unsigned int);
    void ClearUIFlags(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void ResetFossilHunt();
    void ResetResearchManager();

private:
    void CreateDebugIsland();
    void CreateInitialEnclosure();

public:
    bool GetToggleParkOpenClosedInfo(Toshi::TLString& title, Toshi::TLString& message, Toshi::TLString& action);

private:
    void CreateInitialDinosaurs();
    void CreateInitialRoads();

public:
    enum ISLAND_CREATION
    {
    };
    static ISLAND_CREATION s_eIslandCreationType;

private:
    void CreateInitialStructures();

public:
    void CreateBuilding(const char* type, int x, int y, int z, const Toshi::TVector3& direction);

public:
    AUnitBuilding* GetJpiBuilding() const;

public:
    bool DebugPlaceThings(int);

private:
    bool DebugPlaceBuildings();
    bool DebugPlaceDinosaurs();
    void GenerateTerrain();

public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

private:
    bool SerialiseTerrain(ASaveData& data);
    bool DeserialiseTerrain(ASaveData& data);

public:
    bool DebugPlaceFences();
    bool DebugPlaceRoads();

private:
    bool DebugPlaceVisitors();
};

#endif
