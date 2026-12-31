// AMission (SimJP.exe): one mission and the script functions it offers.
#ifndef AMISSION_H
#define AMISSION_H
#include "AMiniGameState.h"
#include "TObject.h"
#include "AActiveUnit.h"
#include "ACommonBuildingComponent.h"
#include "ASteer.h"
#include "ADissolveState.h"
#include "AGameDialog.h"
#include "AHudElement.h"
#include "APositionArrow.h"
#include "AStateClasses.h"
#include "TArray.h"
#include "TCString.h"
#include "TMap.h"

class AActualStaffController;
class ADinoInfo;
class AGUIMenuItem;
class PPropertyValue;

class AMiniGameState;

using Toshi::TClass;
using Toshi::TObject;

struct AMissionFSM;
struct AMissionFSMState;

class ASaveData;
class ACorporateInfo : public Toshi::TObject
{
public:
    virtual ~ACorporateInfo();
    enum INGENCEO { };
    INGENCEO GetCurrentCEO() const;
    /* 0x04 */ float m_fCphilFinal;
    /* 0x08 */ float m_fCphil;
public:
    void ForceSetCphil(float value);
    void Create();

    TOSHI_DECLARE_CLASS(ACorporateInfo)

public:
    float GetCurrentTaxRate();

public:
    ACorporateInfo();

private:
    /* 0x0C */ float m_fNextUpdateTime;

public:
    float GetCurrentCPHIL();

public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

public:
    void TimeUpdate(float deltaTime, float time);

private:
    void UpdateCPHIL(float deltaTime, float time);
};

class MiniGameParamListNode;

class AMiniGameController : public Toshi::TObject
{
public:
    enum EnumeratedMiniGameType                     // names: caller (CreateMiniGame)
    {
        MINIGAME_RANGER_ATTACK,
        MINIGAME_SAFARI,
        MINIGAME_BALLOON
    };

    void ClearAllParams();
    static void __stdcall ToggleCheatVehicleShootMode();
    AMiniGameState* CreateMiniGame(AUnit* unit, EnumeratedMiniGameType type, const int& list, const bool& fadeIn);
public:
    struct MiniGameControllerEvent
    {
        /* 0x00 */ int m_iType;                 // names: caller (AMission::OnMiniGameControllerEvent)
        /* 0x04 */ AMiniGameState* m_pState;
    };

    __declspec(dllexport) Toshi::TEmitter<AMiniGameController, MiniGameControllerEvent>& GetEventEmitter()
    {
        return m_oEventEmitter;
    }
    __declspec(dllexport) void SetDefaultParamList(const int& list)
    {
        m_iDefaultParamList = list;
    }
    void SetParam(const int& list, const AParams& params, const AParams& result);
    void AddParam(const int& list, const AParams& params, const AParams& result);
    void AddList(const int& id);
    void RemoveList(const int& id);

private:
    static unsigned char m_uiCheats;

    MiniGameParamListNode* FindNodeByID(const int& id);

    /* 0x04 */ Toshi::TNodeList<MiniGameParamListNode> m_oParamLists;
    /* 0x14 */ int m_iDefaultParamList;
    /* 0x18 */ Toshi::TListener<AMiniGameController, AMiniGameState, AMiniGameState::MiniGameEvent> m_oMiniGameListener;
    /* 0x2C */ Toshi::TEmitter<AMiniGameController, MiniGameControllerEvent> m_oEventEmitter;

    TOSHI_DECLARE_CLASS(AMiniGameController)

public:
    AMiniGameController();
    virtual ~AMiniGameController();

private:
    static bool __stdcall OnMiniGameEvent(AMiniGameController*, AMiniGameState*, AMiniGameState::MiniGameEvent*);
public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);
};

extern APlayerInfo* g_85004c;
extern AParkInfo* g_850048;
extern AParkManager* g_850030;
extern APhotoAlbum* g_850044;
extern ACorporateInfo* g_850050;
extern AMiniGameController* g_85003c;
extern bool g_850460;
extern bool g_84e550;
extern class AWeatherManager* g_8500a0;
extern class AMissionController* g_852e44;

class __declspec(dllexport) AMission : public Toshi::TObject, public Toshi::TNodeList<AMission>::TNode
{
    TOSHI_DECLARE_CLASS(AMission)

public:
    // What the picture dialog announces; names from the script functions that pass each value
    enum eMissionDialog
    {
        MISSIONDIALOG_MESSAGE = 0,
        MISSIONDIALOG_INTRO = 1,
        MISSIONDIALOG_VICTORY = 3,
        MISSIONDIALOG_FAILURE = 4
    };

    // The entries of .info in a mission file (AMissionParser::StringToMissionInfo)
    enum eMissionInfo
    {
        MISSIONINFO_UNKNOWN = 0,
        MISSIONINFO_BUDGET = 1,
        MISSIONINFO_SAVESTATE = 2,
        MISSIONINFO_OBJECTIVES = 3,
        MISSIONINFO_GIVERESEARCH = 4
    };

    enum eMiniGame
    {
    };

    struct HintInfo
    {
        /* 0x00 */ int m_iFlag;             // bit of m_iHintFlags that switches the hint off
        /* 0x04 */ int m_iObjective;        // name: caller (ShowHint); negative for a hint with a text of its own
        /* 0x08 */ Toshi::TLString m_oText;
        /* 0x0C */ int m_iTextType;         // which text of the objective: 0 name, 1 tip, 2 description
    };

public:
    AMission(bool resumed = false);     // CreateObject passes 0

public:
    static void __stdcall RegisterActionFunctions();
    virtual bool IsSerialiseable();
    __declspec(dllexport) bool HasResumed()
    {
        return m_bResumed;
    }
    __declspec(dllexport) AParams& GetVars()
    {
        return m_oVars;
    }
    AParam GetDinoCount(const AParams& params, AParams& result);
    AParam LockCurrentWeather(const AParams& params, AParams& result);
    AParam RemoveBuildingArrow(const AParams& params, AParams& result);
    AParam HasMissionTimerElapsed(const AParams& params, AParams& result);
    AParam StartMissionTimer(const AParams& params, AParams& result);
    AParam StartTimer(const AParams& params, AParams& result);
    AParam HasTimerElapsed(const AParams& params, AParams& result);
    AParam SetHintFlag(const AParams& params, AParams& result);
    AParam SetObjectiveStatus(const AParams& params, AParams& result);
    AParam TriggerConditionMet(const AParams& params, AParams& result);
    AParam SetAreaTriggerColour(const AParams& params, AParams& result);
    AParam GetVisitorSatisfaction(const AParams& params, AParams& result);
    AParam SetDinoLysineLevel(const AParams& params, AParams& result);
    AParam CheckDinoLysineLevels(const AParams& params, AParams& result);
    AParam SetDiseaseLevel(const AParams& params, AParams& result);
    AParam DinoHunted(const AParams& params, AParams& result);
    AParam MakeDinoEscape(const AParams& params, AParams& result);
    AParam GetCurrentFunds(const AParams& params, AParams& result);
    AParam GetParkRating(const AParams& params, AParams& result);
    AParam GetCleanerCount(const AParams& params, AParams& result);
    AParam GetPhotosAvailable(const AParams& params, AParams& result);
    AParam GetPhotosUsed(const AParams& params, AParams& result);
    AParam GetTotalPhotoScore(const AParams& params, AParams& result);
    AParam ResetPhotoAlbum(const AParams& params, AParams& result);
    AParam SetMissionWon(const AParams& params, AParams& result);
    AParam RemoveGenericDestRadarTarget(const AParams& params, AParams& result);
    AParam ClearAllMiniGameParams(const AParams& params, AParams& result);
    AParam SendVisitors(const AParams& params, AParams& result);
    AParam FencesUpgraded(const AParams& params, AParams& result);
    AParam TreesPlanted(const AParams& params, AParams& result);
    AParam GetIngenCEO(const AParams& params, AParams& result);
    AParam GetVisitorCount(const AParams& params, AParams& result);
    AParam GetEscapedDinoCount(const AParams& params, AParams& result);
    AParam GetVisitorFatalities(const AParams& params, AParams& result);
    AParam ClearUnitSelections(const AParams& params, AParams& result);
    AParam HideHint(const AParams& params, AParams& result);
    AParam ObjectivesClosed(const AParams& params, AParams& result);
    AParam SysInternalSpawnMission(const AParams& params, AParams& result);
    AParam IsDisplayingHelpDialog(const AParams& params, AParams& result);
    bool IsVictorious();
    AParam OpenPark(const AParams& params, AParams& result);
    AParam SetParkOpen(const AParams& params, AParams& result);
    AParam SetEmergencyMode(const AParams& params, AParams& result);
    AParam SendWeather(const AParams& params, AParams& result);
    AParam SetCPHIL(const AParams& params, AParams& result);
    AParam SetDefaultMiniGameParamList(const AParams& params, AParams& result);
    AParam SetMaximumPhotos(const AParams& params, AParams& result);
    AParam SetMiniGameParam(const AParams& params, AParams& result);
    AParam AddMiniGameParam(const AParams& params, AParams& result);
    AParam NumCompleteObjectives(const AParams& params, AParams& result);
    AParam GetObjectiveStatus(const AParams& params, AParams& result);
    AParam HasMiniGameEnded(const AParams& params, AParams& result);
    AParam HasSafariJeepReturned(const AParams& params, AParams& result);
    AParam IsMiniGameUnitDestroyed(const AParams& params, AParams& result);
    AParam SetCurrentMiniGameParamList(const AParams& params, AParams& result);

private:
    /* 0x10 */ AMissionFSM* m_pFSM;
    /* 0x14 */ AMissionFSMState* m_pState;
    /* 0x18 */ AParams m_oVars;
    /* 0x24 */ unsigned int m_uiFlags;
    /* 0x28 */ bool m_bResumed;
    /* 0x29 */ unsigned char m_unk29[3];
    /* 0x2C */ float m_afTimers[6];
    /* 0x44 */ float m_fMissionTimer;
    /* 0x48 */ ATimeLeftHudElement m_oMissionTimer;
    /* 0x70 */ int m_iEndReason;       // name: string (Serialise)
    /* 0x74 */ int m_iCurrentMiniGameParamList;
    /* 0x78 */ Toshi::TManagedPtr<AUnitProxy> m_pRadarTarget;       // name: guess (SetGenericDestRadarTarget)
    /* 0x7C */ bool m_bHasRadarDestTarget;       // name: string (Serialise)
    /* 0x7D */ unsigned char m_unk7D[3];
    /* 0x80 */ APositionArrow* m_pBuildingArrow; // name: caller (RemoveBuildingArrow)
    /* 0x84 */ Toshi::TManagedPtr<AUnitProxy> m_pMiniGameUnit;      // name: caller (RetrieveMiniGameUnitID)
    /* 0x88 */ Toshi::TArray<HintInfo> m_aHints;                     // name: caller (ShowNextHint)
    /* 0x98 */ Toshi::TArray<HintInfo>::Iterator m_itCurrentHint;
    /* 0xA0 */ unsigned int m_uiHintFlags; // name: caller (SetHintFlag)

public:
    AParam GetParkMode(const AParams& params, AParams& result);
    AParam SetMissionParameters(const AParams& params, AParams& result);
    AParam SetObjectiveParameters(const AParams& params, AParams& result);
    AParam RemoveAllMailMessages(const AParams& params, AParams& result);
    AParam SysInternalObjParamFn(const AParams& params, AParams& result);
    AParam SysInternalMisParamFn(const AParams& params, AParams& result);
    AParam SysInternalGetParamOneFn(const AParams& params, AParams& result);

private:
    static bool __stdcall OnTransitionEnd(AMission* mission, ADissolveState* state, ADissolveState::ADissolveEvent* event);
    static bool __stdcall OnCloseGameDialog(AMission* mission, AGameDialog* dialog, AGameDialog::DialogEvent* event);
    static bool __stdcall OnDissolveEnd(AMission* mission, ADissolveState* state, ADissolveState::ADissolveEvent* event);
    static bool __stdcall OnSteerEvent(AMission* mission, ASteer* steer, ASteer::SteerEvent* event);

private:
    bool HasCompletedPhotoRequirements();
    bool AddPhotoRequirementDinosaurInState(const Toshi::TCString& name, const Toshi::TCString& state, const int& count);
    bool AddPhotoRequirementDinosaur(const Toshi::TCString& name, const int& count);

private:
    /* 0xA4 */ bool m_bHintShown;           // name: guess, cleared by HideHint
    /* 0xA5 */ bool m_unkA5;
    /* 0xA6 */ bool m_unkA6;
    /* 0xA7 */ unsigned char m_unkA7;
    // What a dinosaur can be doing ("Drinking" 1, "Eating" 2, "Violent" 3, "Playing" 4, "Hunting" 5, "Sleeping" 6, "Idle" 0)
    /* 0xA8 */ Toshi::TMap<Toshi::TPCString, int, Toshi::TComparator<Toshi::TPCString> > m_oDriveNames;       // Create fills it
    /* 0xB8 */ Toshi::TListener<AMission, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oHelpInfoListener;
    /* 0xCC */ Toshi::TListener<AMission, ADissolveState, ADissolveState::ADissolveEvent> m_oTransitionListener;
    /* 0xE0 */ Toshi::TListener<AMission, AGameDialog, AGameDialog::DialogEvent> m_oGameDialogListener;
    /* 0xF4 */ Toshi::TListener<AMission, ASteer, ASteer::SteerEvent> m_oSteerListener;
    /* 0x108 */ Toshi::TListener<AMission, AMiniGameState, AMiniGameState::MiniGameEvent> m_oMiniGameListener;
    /* 0x11C */ Toshi::TListener<AMission, AMiniGameController, AMiniGameController::MiniGameControllerEvent> m_oControllerListener;
    /* 0x130 */ Toshi::TListener<AMission, ADissolveState, ADissolveState::ADissolveEvent> m_oDissolveListener;
    // The menu items the tutorial flashes, and the matching items of the toolbar menu
    /* 0x144 */ AGUIMenuItem* m_pBuildMenuItem;
    /* 0x148 */ AGUIMenuItem* m_pManagerMenuItem;
    /* 0x14C */ AGUIMenuItem* m_pDinosaursMenuItem;
    /* 0x150 */ AGUIMenuItem* m_pActionsMenuItem;
    /* 0x154 */ AGUIMenuItem* m_pBuildToolbarItem;
    /* 0x158 */ AGUIMenuItem* m_pManagerToolbarItem;
    /* 0x15C */ AGUIMenuItem* m_pDinosaursToolbarItem;
    /* 0x160 */ AGUIMenuItem* m_pActionsToolbarItem;

    static const Toshi::TCString sm_sMetAllPhotoRequirements;
    static const Toshi::TCString sm_sTakenPhotoOfDinosaur;
    static const Toshi::TCString sm_sTakenPhotoOfDinosaurInState;
    static const Toshi::TCString sm_sLastPhotoWasOfDinosaur;
    static const Toshi::TCString sm_sPhotoOfDinosaur;
    static const Toshi::TCString sm_sPhotoOfDinosaurInState;
public:
    virtual ~AMission();
    bool Create(AMissionFSM* fsm);
    bool Update();
private:
    static bool __stdcall OnMiniGameEvent(AMission* mission, AMiniGameState* state, AMiniGameState::MiniGameEvent* event);
public:
public:
    AParam GetRandomFloat(const AParams& params, AParams& result);
    AParam GetRandomInt(const AParams& params, AParams& result);
    AParam AddImm(const AParams& params, AParams& result);
    AParam Sub(const AParams& params, AParams& result);
    AParam SubImm(const AParams& params, AParams& result);
    AParam SubVarFromVar(const AParams& params, AParams& result);
    AParam Clip(const AParams& params, AParams& result);
    AParam SetMessageLocale(const AParams& params, AParams& result);
    AParam SetMessageLocaleFormat(const AParams& params, AParams& result);
    AParam SetMessageModelessLocale(const AParams& params, AParams& result);
    AParam SetMessageModelessLocaleFormat(const AParams& params, AParams& result);
    AParam SendMail(const AParams& params, AParams& result);
    AParam ShowMissionIntro(const AParams& params, AParams& result);
    AParam ShowMissionVictory(const AParams& params, AParams& result);
    AParam ShowMissionFailure(const AParams& params, AParams& result);
    AParam ShowPhotoAnalyserDialog(const AParams& params, AParams& result);
    AParam ShowTutorialMessage(const AParams& params, AParams& result);
    AParam ShowTutorialMessageNow(const AParams& params, AParams& result);
    AParam ShowObjectiveMessage(const AParams& params, AParams& result);
    AParam ShowObjectiveTip(const AParams& params, AParams& result);
    AParam ShowLocaleMessageHint(const AParams& params, AParams& result);
    AParam ShowMiniGameLocaleMessageHint(const AParams& params, AParams& result);
    AParam SetObjectiveParametersFromVars(const AParams& params, AParams& result);
    AParam ShowGameDialog(const AParams& params, AParams& result);
    AParam SaveOptions(const AParams& params, AParams& result);
    AParam ShowMessageConcat(const AParams& params, AParams& result);
    AParam ClearHintFlag(const AParams& params, AParams& result);
    AParam ShowNextHint(const AParams& params, AParams& result);
    AParam SysInternalHintFn(const AParams& params, AParams& result);
    AParam SysInternalHintObjFn(const AParams& params, AParams& result);
    AParam StartMenuFlash(const AParams& params, AParams& result);
    AParam StopMenuFlash(const AParams& params, AParams& result);
    AParam EnableMissionTimer(const AParams& params, AParams& result);
    AParam GetStatistic(const AParams& params, AParams& result);
    AParam SetWeatherFrequency(const AParams& params, AParams& result);
    AParam RemoveTornados(const AParams& params, AParams& result);
    AParam GetCamera(const AParams& params, AParams& result);
    AParam CameraUpdated(const AParams& params, AParams& result);
    AParam UnitSelected(const AParams& params, AParams& result);
    AParam SetUnitTypeSelectable(const AParams& params, AParams& result);
    AParam DemoCamera(const AParams& params, AParams& result);
    AParam PlayTransition(const AParams& params, AParams& result);
    AParam SetupSpeciesArray(const AParams& params, AParams& result);
    AParam SetupRequiredSpecies(const AParams& params, AParams& result);
    AParam SpeciesExhibited(const AParams& params, AParams& result);
    AParam GetCarnivoreTypeCount(const AParams& params, AParams& result);
    AParam GetHerbivoreTypeCount(const AParams& params, AParams& result);
    AParam GetSpeciesCount(const AParams& params, AParams& result);
    AParam UnitExists(const AParams& params, AParams& result);
    AParam CurrentHatching(const AParams& params, AParams& result);
    AParam GetSickDinoCount(const AParams& params, AParams& result);
    AParam GetEnragedDinoCount(const AParams& params, AParams& result);
    AParam SetDinoDNA(const AParams& params, AParams& result);
    AParam SetAllSpeciesDinoDNA(const AParams& params, AParams& result);
    AParam GetDinoDNA(const AParams& params, AParams& result);
    AParam SetDinoStress(const AParams& params, AParams& result);
    AParam GetDinoTypeCount(const AParams& params, AParams& result);
    AParam SetAllCarnivoresHungry(const AParams& params, AParams& result);
    AParam VaccinateAllDinosaurs(const AParams& params, AParams& result);
    AParam SetDinoTypeToMissionMode(const AParams& params, AParams& result);
    AParam SetDinoTypeToIdle(const AParams& params, AParams& result);
    AParam SetRandomDinosToState(const AParams& params, AParams& result);
    AParam SetRandomDinoToState(const AParams& params, AParams& result);
    AParam IsSedated(const AParams& params, AParams& result);
    AParam DisableDinoComatose(const AParams& params, AParams& result);
    AParam CheckVisitorFatalities(const AParams& params, AParams& result);
    AParam SetVisitorFlag(const AParams& params, AParams& result);
    AParam SetAllVisitorFlags(const AParams& params, AParams& result);
    AParam GetCurrentProfit(const AParams& params, AParams& result);
    AParam GetExperienceRating(const AParams& params, AParams& result);
    AParam UnitQueried(const AParams& params, AParams& result);
    AParam GetElapsedTime(const AParams& params, AParams& result);
    AParam SetGameState(const AParams& params, AParams& result);
    AParam IsCurrentGameState(const AParams& params, AParams& result);
    AParam NotCurrentGameState(const AParams& params, AParams& result);
    AParam SetFeatureAllowed(const AParams& params, AParams& result);
    AParam IsFeatureAvailable(const AParams& params, AParams& result);
    AParam IsCurrentSequence(const AParams& params, AParams& result);
    AParam IsCurrentResearch(const AParams& params, AParams& result);
    AParam GetAllocatedFossilTeams(const AParams& params, AParams& result);
    AParam ShowObjectives(const AParams& params, AParams& result);
    AParam IsCurrentHunt(const AParams& params, AParams& result);
    AParam FossilsFound(const AParams& params, AParams& result);
    AParam AccumulateStatistic(const AParams& params, AParams& result);
    AParam SetStatistic(const AParams& params, AParams& result);
    AParam GetBuildingCount(const AParams& params, AParams& result);
    AParam GetBuildingProximity(const AParams& params, AParams& result);
    AParam SetBuildingDamage(const AParams& params, AParams& result);
    AParam AttractionExisits(const AParams& params, AParams& result);
    AParam SetBuildingArrowFront(const AParams& params, AParams& result);
    AParam SetBuildingArrowTop(const AParams& params, AParams& result);
    AParam CheckArrowProximity(const AParams& params, AParams& result);
    AParam IsUnitDead(const AParams& params, AParams& result);
    AParam FindUnitType(const AParams& params, AParams& result);
    AParam CloseBuilding(const AParams& params, AParams& result);
    AParam SelectUnit(const AParams& params, AParams& result);
    AParam StartMiniGame(const AParams& params, AParams& result);
    AParam EndMiniGame(const AParams& params, AParams& result);
    AParam FocusRequirementsMet(const AParams& params, AParams& result);
    AParam SetGenericDestRadarTarget(const AParams& params, AParams& result);
    AParam RetrieveMiniGameUnitID(const AParams& params, AParams& result);
    AParam FindSpecialVisitor(const AParams& params, AParams& result);
    AParam NumHatcheriesOperating(const AParams& params, AParams& result);
    AParam GetDinoTypeCountInArea(const AParams& params, AParams& result);
    AParam SetMusterTargetToAreaCentre(const AParams& params, AParams& result);
    AParam SetMusterTarget(const AParams& params, AParams& result);
    AParam IsUnitBeingRescued(const AParams& params, AParams& result);
    AParam IsUnitRescued(const AParams& params, AParams& result);
    AParam ForceLeavePark(const AParams& params, AParams& result);
    AParam IsJeepAtDepot(const AParams& params, AParams& result);
    AParam IsJeepDestroyed(const AParams& params, AParams& result);
    AParam DinoLureEmitGasNow(const AParams& params, AParams& result);
    AParam SedateDinosOnTriggerArea(const AParams& params, AParams& result);
    AParam SetAvoidBeaconInstRecharge(const AParams& params, AParams& result);
    AParam SetUnitUserControlEnable(const AParams& params, AParams& result);
    AParam IsCurrentTarget(const AParams& params, AParams& result);
    AParam NumBeaconsOperating(const AParams& params, AParams& result);
    AParam SetAllSafariDepotsAutoSpawn(const AParams& params, AParams& result);
    AParam ResetDeadJeeps(const AParams& params, AParams& result);
    AParam SetJeepsAvailable(const AParams& params, AParams& result);
    AParam SetJeepsRemaining(const AParams& params, AParams& result);
    AParam FadeOutAndRespawnJeep(const AParams& params, AParams& result);
    AParam AddRequirement(const AParams& params, AParams& result);
    AParam RemoveRequirement(const AParams& params, AParams& result);
    AParam HasCompletedRequirement(const AParams& params, AParams& result);
    AParam UnlockMission(const AParams& params, AParams& result);
    AParam SetObjectiveScore(const AParams& params, AParams& result);
    AParam SetPhotoAnalyserParam(const AParams& params, AParams& result);
    AParam ShowPhotoAlbumDialog(const AParams& params, AParams& result);
    AParam TakenPhotoOfDinosaur(const AParams& params, AParams& result);
    AParam SysInternalInfoFn(const AParams& params, AParams& result);
    AParam SysInternalSystemActiveFn(const AParams& params, AParams& result);
    AParam SysInternalGetParamVarFn(const AParams& params, AParams& result);
    AParam SysInternalFeatureDisableFn(const AParams& params, AParams& result);
    AParam SysInternalFeatureEnableFn(const AParams& params, AParams& result);
    AParam SysInternalResearchDisableFn(const AParams& params, AParams& result);
    AParam SysInternalMailDisableFn(const AParams& params, AParams& result);
    AParam SysInternalFossilsEnableFn(const AParams& params, AParams& result);
private:
    bool IsSpeciesInSet(int, ADinoInfo const*) const;
    void FormatMessageA(int, const AParams&, const AParams&, Toshi::TLString&) const;
    void ParamToPropertyValue(const AParam&, PPropertyValue&) const;
    void ParamToString(const AParam&, Toshi::TWString&) const;
    AUnit* FindUnit(const Toshi::TPCString&) const;
    bool DisplayDialog(const Toshi::TLString&, Toshi::TLString);
    bool DisplayFaceDialog(const Toshi::TLString&, Toshi::TLString, const Toshi::TCString&, eMissionDialog);
    bool IsPhotoRequirementMetDinosaur(const Toshi::TCString&, const int&);
    bool IsPhotoRequirementMetDinosaurInState(const Toshi::TCString&, const Toshi::TCString&, const int&);
    AMiniGameState* CreateMiniGame(eMiniGame, bool);
    void ShowHint(const HintInfo&);
    void PlayVictoryVO();
    void PlayIntroVO();
    void PlayFailureVO();
    static bool __stdcall OnHelpInfo(AMission*, AMessagePopupState*, AMessagePopupState::ResponseEvent*);
    static bool __stdcall OnMiniGameControllerEvent(AMission*, AMiniGameController*, AMiniGameController::MiniGameControllerEvent*);
public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);
};

#endif
