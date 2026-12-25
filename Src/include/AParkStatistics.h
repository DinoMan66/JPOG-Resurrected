// AParkStatistics (SimJP.exe): the figures the park keeps about itself.
#ifndef APARKSTATISTICS_H
#define APARKSTATISTICS_H
#include "TPString.h"
#include "TObject.h"
#include "AAccessorTable.h"

class AAccessorTable;
class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

class AParkStatistics : public Toshi::TObject
{
    friend class AHeadOfficePerformanceDialog;
    TOSHI_DECLARE_CLASS(AParkStatistics)

public:
    virtual ~AParkStatistics();

public:
    friend class AParkManager;
    AParkStatistics();

public:
    enum StatisticType
    {
        NUM_STATISTICS = 38     // name: guess (FindStatisticType's answer for an unknown name; the size of m_aStatistics)
    };
    void AccumulateStatistic(StatisticType type, float amount);
    void SetStatistic(StatisticType type, float value);
    StatisticType FindStatisticType(const Toshi::TPCString& name) const;
    class Statistic
    {
    public:
        // How the values of the shorter period become one value of the longer period
        enum StatisticMode
        {
            MODE_SUM = 0,           // names: guess (f5d4fa0, f5d5340)
            MODE_ACCUMULATE = 1,
            MODE_AVERAGE = 2,
            MODE_CURRENT = 3
        };

        Statistic();
        ~Statistic();

        void Initialise(const char* name, StatisticMode mode, char weeks, char months, char quarters);   // name: guess
        Toshi::TPCString GetName() const
        {
            return m_oName;
        }

        /* 0x00 */ StatisticMode m_eMode;
        /* 0x04 */ char m_cNumWeeks;
        /* 0x05 */ char m_cNumMonths;
        /* 0x06 */ char m_cNumQuarters;
        /* 0x08 */ float* m_pfWeeks;
        /* 0x0C */ float* m_pfMonths;
        /* 0x10 */ float* m_pfQuarters;
        /* 0x14 */ float m_fTotal;
        /* 0x18 */ Toshi::TPCString m_oName;

    public:
        void Serialise(ASaveData& data);
        void Deserialise(ASaveData& data);
        float f5d51b0(int period) const;     // the recent part of the figure
        float f5d56d0() const;
        void f5d4f60(float value);
        void f5d4fa0(float amount);
        void f5d5030();                      // starts a new week
        void f5d5080();                      // starts a new month
        void f5d50e0();                      // starts a new quarter
        float f5d5210(int period) const;
    };

    __declspec(dllexport) const Statistic& GetStatistic(StatisticType type) const
    {
        return m_aStatistics[type];
    }

public:
    struct ParkStatisticsEvent
    {
        /* 0x00 */ int m_iType;
    };

    __declspec(dllexport) Toshi::TEmitter<AParkStatistics, ParkStatisticsEvent>& GetEventEmitter()
    {
        return m_oEventEmitter;
    }
    __declspec(dllexport) int GetCurrentQuartersCount()
    {
        return m_iQuartersCount;
    }
    __declspec(dllexport) int GetCurrentMonthsCount()
    {
        return m_iMonthsCount;
    }
    __declspec(dllexport) int GetCurrentWeeksCount()
    {
        return m_iWeeksCount;
    }
    __declspec(dllexport) AAccessorTable* GetAccessorTable()
    {
        return &m_oAccessorTable;
    }
    __declspec(dllexport) bool IsNewQuarter()
    {
        return m_bNewQuarter;
    }
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

private:
    /* 0x004 */ Statistic m_aStatistics[38];
    /* 0x42C */ int m_iWeeksCount;
    /* 0x430 */ int m_iMonthsCount;
    /* 0x434 */ int m_iQuartersCount;
    /* 0x438 */ Statistic m_unk438[10];
    /* 0x550 */ float m_fNextWeek;
    /* 0x554 */ AAccessorTable m_oAccessorTable;
    /* 0x564 */ unsigned char m_unk564;
    /* 0x565 */ bool m_bNewQuarter;
    /* 0x566 */ unsigned char m_unk566[2];
    /* 0x568 */ Toshi::TEmitter<AParkStatistics, ParkStatisticsEvent> m_oEventEmitter;

public:
    void TimeUpdate(float);

public:
    void AccessGet(int*const, int, PPropertyValue&);
};

#endif
