// AParkInfo (SimJP.exe): ratings and visitor statistics of the park.
#ifndef APARKINFO_H
#define APARKINFO_H
#include "AParkManager.h"
#include "AVisitorInterface.h"
#include "PPropertyValue.h"

#include "AGameController.h"
#include "TNodeList.h"
#include "TManagedPtr.h"
#include "AParkEntranceComponent.h"
#include "AHeadOfficePerformanceData.h"

class AUnitBuilding;

class AParkInfo : public Toshi::TObject
{
    friend class AHeadOfficePerformanceDialog;
    friend class AMission;
    friend class AParkManager;

public:
private:
    bool IsVisitorThoughtValidFromIndex(int index);
public:

private:
    TOSHI_DECLARE_CLASS(AParkInfo)

public:
    void CanModifyParkEntryFee(bool& visible, bool& enabled);
    void CanModifyParkStatus(bool& visible, bool& enabled);
    void GetBreakoutsTotal(PPropertyValue& value);
    void GetBreakoutsRecent(PPropertyValue& value);
    void GetVisFatalityRecent(PPropertyValue& value);
    void GetStaffFatalityTotal(PPropertyValue& value);
    void GetStaffFatalityRecent(PPropertyValue& value);
    void GetVisFatalityTotal(PPropertyValue& value);

    class __declspec(dllexport) HumanFatalityEvent
    {
        friend class AFatalityHudElement;

    public:
        enum HumanType
        {
            HUMANTYPE_FORCE_DWORD = 0x7FFFFFFF
        };

        HumanFatalityEvent(const Toshi::TManagedPtr<AUnitProxy>& unit, int moneyCost, HumanType humanType)
            : m_oUnit(unit), m_iMoneyCost(moneyCost), m_eHumanType(humanType)
        {
        }

        HumanType GetHumanType()
        {
            return m_eHumanType;
        }
        int GetMoneyCost()
        {
            return m_iMoneyCost;
        }
        AUnit* GetUnit();

    private:
        /* 0x00 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
        /* 0x04 */ int m_iMoneyCost;
        /* 0x08 */ HumanType m_eHumanType;
    };

public:
    class ParkRatingChangeEvent
    {
    public:
        // In-class inline: the original never calls it out of line.
        __declspec(dllexport) ParkRatingChangeEvent(int new10Rating, int old10Rating)
        {
            m_iNew10Rating = new10Rating;
            m_iOld10Rating = old10Rating;
        }
        ParkRatingChangeEvent& operator=(const ParkRatingChangeEvent& other);
        int GetNew10Rating();
        int GetOld10Rating();

        /* 0x00 */ int m_iNew10Rating;
        /* 0x04 */ int m_iOld10Rating;
    };

public:
    AParkInfo();
    virtual ~AParkInfo();
public:
    void ClearPerformanceData();
    // In-class inline: ACheatActivator::ActivateCheat has it inline.
    __declspec(dllexport) void ToggleCheatNoFatalityCost()
    {
        m_bCheatNoFatalityCost = !m_bCheatNoFatalityCost;
    }
    AHeadOfficePerformanceData* GetHeadOfficePerformanceData();
    float GetParkDensity();
    AAccessorTable* GetAccessorTable();
    bool DoesParkEntranceExist();
    void SetNextArrivalTime(float time);
    float GetNextArrivalTime() const;
    float GetAveragePop() const;
    float GetAverageSec() const;
    // In-class inline: DebugPlaceVisitors reads it without a call.
    __declspec(dllexport) int GetVisitorPopulation()
    {
        return m_uiVisitorPopulation;
    }
    int GetHighest10Rating() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetCurrent10Rating() const
    {
        return m_iCurrent10Rating;
    }
    // In-class inline: the original never calls it out of line (ASaveData::WriteHeaderBlock reads the member)
    __declspec(dllexport) float GetCurrentESAT() const
    {
        return m_fCurrentESAT;
    }
    AUnitBuilding* GetJPIBuilding();
private:
    void UpdateDensity();
public:
    void SetVisitorFatalityMailTime(float time);
    void SetAverageSec(float security);
    void HaveHadHerbivoreSlaughter();
    void HaveHadTornadoFatality();
    void HaveHadTornado();
    void Create();
    static bool __stdcall OnMovieFinished(AParkInfo* parkInfo, AGameController* controller, AGameController::MovieFinishedEvent* event);
    void SetParkOpened(const int& day, const int& time);
    void ForceSetEsat(float esat);
    int GetNumWaitingTasksRanger();
    int GetNumWaitingTasksCleaner();
    float GetVisitorEnvironmentalDExp();
    float GetVisitorNonViolentDExp();
    float GetVisitorViolentDExp();
    float GetVisitorNeutralDExp();
    float GetVisitorEnvironmentalSec();
    float GetVisitorNonViolentSec();
    float GetVisitorViolentSec();
    float GetVisitorNeutralSec();
    float GetVisitorEnvironmentalSat();
    float GetVisitorNonViolentSat();
    float GetVisitorViolentSat();
    float GetVisitorNeutralSat();
    int GetVisitorEnvironmentalPopulation();
    int GetVisitorNonViolentPopulation();
    int GetVisitorViolentPopulation();
    int GetVisitorNeutralPopulation();
    void GetParkSecurityRating(PPropertyValue& value);
    void GetParkCapacity(PPropertyValue& value);
    void GetParkEntryFee(PPropertyValue& value);
    void ModifyParkEntryFee(const PPropertyValue& value);
    void GetParkDensity(PPropertyValue& value);
    void GetParkPopulation(PPropertyValue& value);
    void GetParkStatus(PPropertyValue& value);
    bool DoesJPIBuildingExist();
    enum CleanerVisitorLevel { };
    CleanerVisitorLevel GetCleanerVisitorLevel();
    enum VisitorType                                            // the order of the population and thought arrays
    {
        VISITORTYPE_VIOLENT,
        VISITORTYPE_NONVIOLENT,
        VISITORTYPE_ENVIRONMENTAL,
        VISITORTYPE_NEUTRAL,
        NUM_VISITOR_TYPES
    };
    enum MsgTypes { };

    bool IsAnyArrivalOccurring() const;
    void AddParkEntrance(AParkEntranceComponent* entrance);
    void RemoveParkEntrance(AParkEntranceComponent* entrance);
    void AddJPIBuilding(AUnitBuilding* building);
    void RemoveJPIBuilding();
    bool CanBuildType(const Toshi::TCString& type, Toshi::TLString& reason);
    void UpdateParkState(AParkManager::ParkState state);
    void VisitorEnteredPark(AVisitorInterface& visitor);
    void VisitorChangedThought(int oldThought, int newThought, AVisitorInterface& visitor);
    void CauseMessage(MsgTypes type);
    void GetTopVisitorThought(int* const index, int unk, PPropertyValue& value);
    void GetVisitorNeutralThoughtDesc(PPropertyValue& value);
    void GetVisitorViolentThoughtDesc(PPropertyValue& value);
    void GetVisitorNonViolentThoughtDesc(PPropertyValue& value);
    void GetVisitorEnvironmentalThoughtDesc(PPropertyValue& value);
private:
    void GetVisitorThoughtFromIndex(int index, int unk, PPropertyValue& value);
public:
    void UpdateFinancialQuarter();
private:
    void UpdateMonthStats();
public:
    void ForceModifyEsat(float change);

private:
    AParkEntranceComponent* ChooseFreeParkEntrance();
    static int sm_cpszEvent[];
public:
    bool CanHaveVisitorFatalityMailTime(float time);
    int GetNumParkEntrances();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    static int ConvertTo10Rating(float esat);

private:
    float CalculateDensity();
    void ChangeESAT(float esat, bool force);

    /* 0x04 */ float m_fESAT;                                   // name: caller (ForceModifyEsat)
    /* 0x08 */ float m_fCurrentESAT;
    /* 0x0C */ unsigned int m_uiVisitorPopulation;
    /* 0x10 */ int m_aiVisitorPopulation[NUM_VISITOR_TYPES];
    /* 0x20 */ float m_fVisitorThroughput;       // name: string "VisitorThroughput"
    /* 0x24 */ float m_fAverageSec;
    /* 0x28 */ float m_fAveragePop;
    /* 0x2C */ float m_fHeliLoading;             // name: string "HeliLoading"
    /* 0x30 */ float m_fHeliPeriod;              // name: string "HeliPeriod"
    /* 0x34 */ float m_fNextArrivalTime;
    /* 0x38 */ bool m_bHaveHadArrival;           // name: string "HaveHadArrival"
    /* 0x39 */ unsigned char m_unk39[3];
    /* 0x3C */ float m_fTerrainScore;            // name: string "TerrainScore"
    /* 0x40 */ float m_fParkDensity;
    /* 0x44 */ float m_fNextVDistUpdateTime;     // name: string "NextVDistUpdateTime"
    /* 0x48 */ Toshi::TNodeList<AParkEntranceComponent> m_oParkEntrances;    // name: caller (AddParkEntrance)
    /* 0x58 */ Toshi::TManagedPtr<AUnitProxy> m_pJPIBuilding;
    /* 0x5C */ AAccessorTable m_oAccessorTable;
    /* 0x6C */ float m_afVDistWeights[4];         // names: string "VDistWeights", "VDistWeightsFinal", "VDistOffsetAdv" (Serialise)
    /* 0x7C */ float m_afVDistWeightsFinal[4];
    /* 0x8C */ float m_afVDistOffsetAdv[4];
    /* 0x9C */ int* m_piThoughts;                               // the visitors with each thought; name: caller (VisitorChangedThought)
    /* 0xA0 */ int m_aiTopThoughts[3];                          // name: caller (GetTopVisitorThought)
    /* 0xAC */ int* m_apiThoughtsOfType[NUM_VISITOR_TYPES];     // name: caller (VisitorChangedThought)
    /* 0xBC */ int m_aiTopThoughtsOfType[NUM_VISITOR_TYPES];    // name: caller (GetVisitorViolentThoughtDesc)
    /* 0xCC */ float m_afVisitorSat[NUM_VISITOR_TYPES];
    /* 0xDC */ float m_afVisitorSec[NUM_VISITOR_TYPES];
    /* 0xEC */ float m_afVisitorDExp[NUM_VISITOR_TYPES];
    /* 0xFC */ float m_fNextFossilMarketTime;    // name: string "NextFossilMarketTime"
    /* 0x100 */ Toshi::TEmitter<AParkInfo, ParkRatingChangeEvent> m_oParkRatingChangeEmitter;
    /* 0x10C */ Toshi::TEmitter<AParkInfo, HumanFatalityEvent> m_oFatalityEmitter;
    /* 0x118 */ bool m_bBdayEvent;               // name: string "BdayEvent"
    /* 0x119 */ bool m_bFatalityEvent;           // name: string "FatalityEvent"
    /* 0x11A */ bool m_bOneTimeOneStarParkRatingEvent; // name: string "m_bOneTimeOneStarParkRatingEvent"
    /* 0x11B */ bool m_bOneTimeThreeStarParkRatingEvent; // name: string "m_bOneTimeThreeStarParkRatingEvent"
    /* 0x11C */ bool m_bOneTimeFiveStarParkRatingEvent; // name: string "m_bOneTimeFiveStarParkRatingEvent"
    /* 0x11D */ bool m_bHasFinancialWarning;     // name: string "HasFinancialWarning"
    /* 0x11E */ unsigned char m_unk11E;
    /* 0x11F */ unsigned char m_unk11F[0x1];
    /* 0x120 */ int m_iParkOpenedDay;
    /* 0x124 */ int m_iParkOpenedTime;
    /* 0x128 */ AHeadOfficePerformanceData* m_pPerformanceData;
    /* 0x12C */ Toshi::TListener<AParkInfo, AGameController, AGameController::MovieFinishedEvent> m_oMovieFinishedListener;
    /* 0x140 */ bool m_bCheatNoFatalityCost;
    /* 0x141 */ unsigned char m_unk141[0x3];
    /* 0x144 */ int m_iCurrent10Rating;
    /* 0x148 */ int m_iHighest10Rating;
    /* 0x14C */ float m_fVisitorFatalityMailTime;
    static const float sm_fFatalityMailPeriod;

public:
    Toshi::TEmitter<AParkInfo, ParkRatingChangeEvent>& GetParkRatingChangeEmitter();

public:
    Toshi::TEmitter<AParkInfo, HumanFatalityEvent>& GetFatalityEmitter();

public:
    int GetCurrentMaxPopulation();

private:
    float CalculateParkVDistStaticAnalysisOffset(int index);

public:
    void UpdateThroughput();

public:
    void ChangeSecurity(float);

public:
    void VisitorLeavingPark(AVisitorInterface &, int);

public:
    AVisitorTypeInfo::VisitorExperienceType GetRandomVisitorExperienceType();

public:
    void ModifyParkStatus(PPropertyValue const &);

private:
    void NewVisitorArrival(float);

private:
    void SendInitialMail();

private:
    void UpdateVDistFinalWeights();
};

#endif
