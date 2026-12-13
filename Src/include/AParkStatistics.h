// AParkStatistics (SimJP.exe): the figures the park keeps about itself.
#ifndef APARKSTATISTICS_H
#define APARKSTATISTICS_H
#include "TObject.h"

class AAccessorTable;
class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

class AParkStatistics : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkStatistics)

public:
    enum StatisticType { };
    class Statistic
    {
    public:
        /* 0x00 */ unsigned char m_unk00[0x1C];

    public:
        void Serialise(ASaveData& data);
        void Deserialise(ASaveData& data);
    };

    const Statistic& GetStatistic(StatisticType type) const;

public:
    struct ParkStatisticsEvent
    {
    };

    Toshi::TEmitter<AParkStatistics, ParkStatisticsEvent>& GetEventEmitter();
    int GetCurrentQuartersCount();
    int GetCurrentMonthsCount();
    int GetCurrentWeeksCount();
    AAccessorTable* GetAccessorTable();
    bool IsNewQuarter();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

private:
    /* 0x004 */ Statistic m_aStatistics[38];
    /* 0x42C */ int m_iWeeksCount;
    /* 0x430 */ int m_iMonthsCount;
    /* 0x434 */ int m_iQuartersCount;
    /* 0x438 */ unsigned char m_unk438[0x118];
    /* 0x550 */ float m_fNextWeek;
    /* 0x554 */ unsigned char m_aAccessorTable[0x11];
    /* 0x565 */ bool m_bNewQuarter;
    /* 0x566 */ unsigned char m_unk566[2];
    /* 0x568 */ Toshi::TEmitter<AParkStatistics, ParkStatisticsEvent> m_oEventEmitter;
};

#endif
