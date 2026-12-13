// AParkInfo (SimJP.exe): ratings and visitor statistics of the park.
#ifndef APARKINFO_H
#define APARKINFO_H
#include "AParkManager.h"
#include "AVisitorInterface.h"
#include "PPropertyValue.h"

class AUnitBuilding;
class AGameController
{
public:
    class MovieFinishedEvent;
};

class AHeadOfficePerformanceData
{
public:
    void Clear();
    void f5aa730();
    void f5aa740(bool fatality);
};

class AAccessorTableData
{
public:
    unsigned char m_unk00[0x20];
};

class AParkInfo : public Toshi::TObject
{
    friend class AMission;

public:
private:
    bool IsVisitorThoughtValidFromIndex(int index);
public:

private:
    TOSHI_DECLARE_CLASS(AParkInfo)

public:
    void CanModifyParkEntryFee(bool& visible, bool& enabled);

    class HumanFatalityEvent
    {
    public:
        enum HumanType
        {
            HUMANTYPE_FORCE_DWORD = 0x7FFFFFFF
        };

        HumanType GetHumanType();
        int GetMoneyCost();

    private:
        /* 0x00 */ int m_unk00;
        /* 0x04 */ int m_iMoneyCost;
        /* 0x08 */ HumanType m_eHumanType;
    };

public:
    class ParkRatingChangeEvent
    {
    public:
        ParkRatingChangeEvent(int new10Rating, int old10Rating);
        ParkRatingChangeEvent& operator=(const ParkRatingChangeEvent& other);
        int GetNew10Rating();
        int GetOld10Rating();

        /* 0x00 */ int m_iNew10Rating;
        /* 0x04 */ int m_iOld10Rating;
    };

public:
    AParkInfo();
public:
    void ClearPerformanceData();
    void ToggleCheatNoFatalityCost();
    AHeadOfficePerformanceData* GetHeadOfficePerformanceData();
    float GetParkDensity();
    AAccessorTable* GetAccessorTable();
    bool DoesParkEntranceExist();
    void SetNextArrivalTime(float time);
    float GetNextArrivalTime() const;
    float GetAveragePop() const;
    float GetAverageSec() const;
    int GetVisitorPopulation();
    int GetHighest10Rating() const;
    int GetCurrent10Rating() const;
    float GetCurrentESAT() const;
    AUnitBuilding* GetJPIBuilding();
private:
    void UpdateDensity();
public:
    void SetVisitorFatalityMailTime(float time);
    void SetAverageSec(float security);
    void HaveHadHerbivoreSlaughter();
    void HaveHadTornadoFatality();
    void HaveHadTornado();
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
    int GetNumParkEntrances();

private:
    float CalculateDensity();
    void ChangeESAT(float esat, bool force);
    void f5c8c20();

    /* 0x04 */ unsigned char m_unk04[0x4];
    /* 0x08 */ float m_fCurrentESAT;
    /* 0x0C */ int m_iVisitorPopulation;
    /* 0x10 */ int m_iVisitorViolentPopulation;
    /* 0x14 */ int m_iVisitorNonViolentPopulation;
    /* 0x18 */ int m_iVisitorEnvironmentalPopulation;
    /* 0x1C */ int m_iVisitorNeutralPopulation;
    /* 0x20 */ unsigned char m_unk20[0x4];
    /* 0x24 */ float m_fAverageSec;
    /* 0x28 */ float m_fAveragePop;
    /* 0x2C */ unsigned char m_unk2C[0x8];
    /* 0x34 */ float m_fNextArrivalTime;
    /* 0x38 */ unsigned char m_unk38[0x8];
    /* 0x40 */ float m_fParkDensity;
    /* 0x44 */ unsigned char m_unk44[0x10];
    /* 0x54 */ int m_iNumParkEntrances;
    /* 0x58 */ AUnitProxy* m_pJPIBuilding;
    /* 0x5C */ AAccessorTableData m_oAccessorTable;
    /* 0x7C */ unsigned char m_unk7C[0x50];
    /* 0xCC */ float m_fVisitorViolentSat;
    /* 0xD0 */ float m_fVisitorNonViolentSat;
    /* 0xD4 */ float m_fVisitorEnvironmentalSat;
    /* 0xD8 */ float m_fVisitorNeutralSat;
    /* 0xDC */ float m_fVisitorViolentSec;
    /* 0xE0 */ float m_fVisitorNonViolentSec;
    /* 0xE4 */ float m_fVisitorEnvironmentalSec;
    /* 0xE8 */ float m_fVisitorNeutralSec;
    /* 0xEC */ float m_fVisitorViolentDExp;
    /* 0xF0 */ float m_fVisitorNonViolentDExp;
    /* 0xF4 */ float m_fVisitorEnvironmentalDExp;
    /* 0xF8 */ float m_fVisitorNeutralDExp;
    /* 0xFC */ unsigned char m_unkFC[0x4];
    /* 0x100 */ Toshi::TEmitter<AParkInfo, ParkRatingChangeEvent> m_oParkRatingChangeEmitter;
    /* 0x10C */ Toshi::TEmitter<AParkInfo, HumanFatalityEvent> m_oFatalityEmitter;
    /* 0x118 */ unsigned char m_unk118[0x8];
    /* 0x120 */ int m_iParkOpenedDay;
    /* 0x124 */ int m_iParkOpenedTime;
    /* 0x128 */ AHeadOfficePerformanceData* m_pPerformanceData;
    /* 0x12C */ unsigned char m_unk12C[0x14];
    /* 0x140 */ bool m_bCheatNoFatalityCost;
    /* 0x141 */ unsigned char m_unk141[0x3];
    /* 0x144 */ int m_iCurrent10Rating;
    /* 0x148 */ int m_iHighest10Rating;
    /* 0x14C */ float m_fVisitorFatalityMailTime;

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
    void CanModifyParkStatus(bool& visible, bool& enabled);
};

#endif
