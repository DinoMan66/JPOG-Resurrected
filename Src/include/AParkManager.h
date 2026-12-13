// AParkManager (SimJP.exe): owner of the park's managers and of the game state.
#ifndef APARKMANAGER_H
#define APARKMANAGER_H
#include "AActualStaffControllerList.h"
#include "AServiceTarget.h"
#include "AUnit.h"
#include "AUnitSelection.h"

class AActualStaffController;
class AAmbientSoundManager;
class AAwardManager;
class ABuildingAnimationSystem;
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
class APhotoAlbum;
class APlayerInfo;
#include "AResearchManager.h"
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

private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();

protected:
    virtual float CalculatePriorityModifier(AActualStaffController* controller, AUnit* unit) const;

protected:
    virtual int CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const;

public:
    ARangerControllerList();
    virtual ~ARangerControllerList();

private:
    /* 0x28 */ bool m_unk28[7];
    /* 0x2F */ bool m_unk2F;
    /* 0x30 */ bool m_unk30;
    /* 0x31 */ bool m_unk31;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* p);

public:
    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;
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
};

class AParkManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkManager)

public:
    class ParkStateEvent { };

public:
    enum ParkState { };
    bool SetParkState(ParkState state);
    void StopParkEmergencySiren();

    AParkManager();
public:
    void SetRecievedVisitorWarning();
    bool HasRecievedVisitorWarning();
    bool SaveAsMission();
    void SetIsNewGame(bool newGame);
    bool IsNewGame();
    static bool __stdcall DoesParkManagerExist();
    __declspec(dllexport) static AParkManager* __stdcall GetParkManager()
    {
        return ms_pInstance;
    }
    static AParkInfo* __stdcall GetParkInfo();
    static APlayerInfo* __stdcall GetPlayerInfo();
    static ACorporateInfo* __stdcall GetCorporateInfo();
    static AParkTime* __stdcall GetParkTime();
    static ALensFlareGroupParticles* __stdcall GetGroupFlares();
    static AScriptMoveManager* __stdcall GetScriptMoveManager();
    static AMiniGameController* __stdcall GetMiniGameController();
    static AAmbientSoundManager* __stdcall GetAmbientSoundManager();
    static ATriggerManager* __stdcall GetTriggerManager();
    static APhotoAlbum* __stdcall GetPhotoAlbum();
    static AEnvironmentManager* __stdcall GetEnvironmentManager();
    static ASteerInteractionManager* __stdcall GetSteerInteractionManager();
    static AParkStatistics* __stdcall GetParkStats();
    static ASecurityManager* __stdcall GetSecurityManager();
    static AMinimap* __stdcall GetMiniMap();
    static ASafariNetworkManager* __stdcall GetSafariNetworkManager();
    static ABuildingAnimationSystem* __stdcall GetBuildingAnimSys();
    static AFossilHuntManager* __stdcall GetFossilHuntManager();
    static AAwardManager* __stdcall GetAwardManager();
    static AResearchManager* __stdcall GetResearchManager();
    static AParkEventSystem* __stdcall GetParkEventSystem();
    static ADNAManager* __stdcall GetDNAManager();
    static AWeatherManager* __stdcall GetWeatherManager();
    static ATreeManager* __stdcall GetTreeManager();
    static AWallManager* __stdcall GetWallManager();
    static ASimJPTerrain* __stdcall GetTerrain();
    static ASteerManager* __stdcall GetSteerManager();
    static ATerrainSelection* __stdcall GetTerrainSelection();
    static AUnitSelection* __stdcall GetUnitSelection();
    static ARoadNetwork* __stdcall GetRoadNetwork();
    bool IsTimeCritical() const;
    void SetTimeCritical(bool critical);
    bool IsPaused() const;
    float GetBuildingFlattenHeight();
    float GetGameTimeScale();
    bool IsDrawCollisionBoxesEnabled() const;
    void ToggleCollisionBoxes();
    AFloatHudElement* GetFloatHudElement();
    void SetSaveAsMission(bool save);
    ARangerControllerList* GetRangerControllerList();
    ACleanerControllerList* GetCleanerControllerList();
    AActualStaffControllerList* GetStaffControllerList(int type);
    ParkState GetToggleParkOpenClosedState();
public:
    ParkState GetToggleParkEmergencyState();
public:
    bool ToggleParkEmergencyMode();
    bool ToggleParkOpenClosed();
    static void __stdcall SafePause(bool pause);
    ParkState GetParkState() const;
private:
    void CreateInitialStaff();
    void CreateDebugIslaNubla();

private:
    bool f5ce830(ParkState state);
    void f5cea20(bool pause);

    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ bool m_bDrawCollisionBoxes;
    /* 0x25 */ bool m_bTimeCritical;
    /* 0x26 */ unsigned char m_unk26[2];
    /* 0x28 */ float m_fGameTimeScale;
    /* 0x2C */ float m_fBuildingFlattenHeight;
    /* 0x30 */ int m_iPauseCount;
    /* 0x34 */ ParkState m_eParkState;
    /* 0x38 */ unsigned char m_unk38[0xC];
    /* 0x44 */ AActualStaffControllerList** m_ppStaffControllerList;
    /* 0x48 */ unsigned char m_unk48[0x28];
    /* 0x70 */ AFloatHudElement* m_pFloatHudElement;
    /* 0x74 */ unsigned char m_unk74[0xC];
    /* 0x80 */ int m_iEmergencySiren;
    /* 0x84 */ unsigned char m_unk84[0x1];
    /* 0x85 */ bool m_bNewGame;
    /* 0x86 */ bool m_unk86;
    /* 0x87 */ bool m_bSaveAsMission;
    /* 0x88 */ bool m_bRecievedVisitorWarning;
    /* 0x89 */ unsigned char m_unk89[0x3];
    /* 0x8C */ Toshi::TEmitter<AParkManager, ParkStateEvent> m_oParkStateEmitter;

    static AParkManager* ms_pInstance;
    static AParkInfo* ms_pParkInfo;
    static APlayerInfo* ms_pPlayerInfo;
    static ACorporateInfo* ms_pCorporateInfo;
    static AParkTime* ms_pParkTime;
    static ALensFlareGroupParticles* ms_pGroupFlares;
    static AScriptMoveManager* ms_pScriptMoveManager;
    static AMiniGameController* ms_pMiniGameController;
    static AAmbientSoundManager* ms_pAmbientSoundManager;
    static ATriggerManager* ms_pTriggerManager;
    static APhotoAlbum* ms_pPhotoAlbum;
    static AEnvironmentManager* ms_pEnvironmentManager;
    static ASteerInteractionManager* ms_pSteerInteractionManager;
    static AParkStatistics* ms_pParkStats;
    static ASecurityManager* ms_pSecurityManager;
    static AMinimap* ms_pMiniMap;
    static ASafariNetworkManager* ms_pSafariNetworkManager;
    static ABuildingAnimationSystem* ms_pBuildingAnimSys;
    static AFossilHuntManager* ms_pFossilHuntManager;
    static AAwardManager* ms_pAwardManager;
    static AResearchManager* ms_pResearchManager;
    static AParkEventSystem* ms_pParkEventSystem;
    static ADNAManager* ms_pDNAManager;
    static AWeatherManager* ms_pWeatherManager;
    static ATreeManager* ms_pTreeManager;
    static AWallManager* ms_pWallManager;
    static ASimJPTerrain* ms_pTerrain;
    static ASteerManager* ms_pSteerManager;
    static ATerrainSelection* ms_pTerrainSelection;
    static AUnitSelection* ms_pUnitSelection;
    static ARoadNetwork* ms_pRoadNetwork;

public:
    bool IsEmergencyMode();

public:
    Toshi::TEmitter<AParkManager, ParkStateEvent>& GetParkStateEmitter();
};

#endif
