// AParkTime (SimJP.exe): the park clock and calendar.
#ifndef APARKTIME_H
#define APARKTIME_H
#include "TObject.h"

extern float g_8b2ce8;
extern float g_8b2cec;
extern float g_8b2cf0;
extern float g_8b2cf4;

class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

class AParkTime : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkTime)

public:
    virtual ~AParkTime();

public:
    AParkTime();

public:
    class CalendarEvent
    {

private:
        /* 0x00 */ int m_iMonth;
        /* 0x04 */ int m_iYear;

    public:
        CalendarEvent() {}
        CalendarEvent(int month, int year);
        CalendarEvent& operator=(const CalendarEvent& other);
        int GetMonth();
        friend class AParkTime;

    public:
        int GetYear();
    };

    Toshi::TEmitter<AParkTime, CalendarEvent>& GetCalendarEmitter();
    bool IsNewMonth();
    void Create();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) unsigned int GetCalanderMonth() const
    {
        return m_uiMonth;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) unsigned int GetCalanderYear() const
    {
        return m_uiYear;
    }
    friend class AGameController;
    friend class AHeadOfficeGameEventDialog;
    friend class AMission;
    friend class AMiniGameState;
    friend class ADinoLureComponent;
    __declspec(dllexport) float GetTotalParkTime() const
    {
        return m_fTotalParkTime;
    }
    float GetOpenParkTime() const;
    float GetTotalGameYears() const;
    float GetTotalGameMonths() const;
    float GetTotalGameWeeks() const;
    float GetTotalGameDays() const;
    void ConvertTimeToDate(float time, int& month, unsigned int& year);

private:
    /* 0x04 */ float m_fOpenParkTime;
    /* 0x08 */ float m_fTotalParkTime;
    /* 0x0C */ unsigned int m_uiYear;
    /* 0x10 */ unsigned int m_uiMonth;
    /* 0x14 */ float m_fCalMonthChange;
    /* 0x18 */ bool m_bNewMonth;
    /* 0x1C */ float m_fSecondTimer;
    /* 0x20 */ float m_fQuarterSecondTimer;
    /* 0x24 */ Toshi::TEmitter<AParkTime, CalendarEvent> m_oCalendarEmitter;

public:
    __declspec(dllexport) bool IsNewQuarterSecond()
    {
        return m_fQuarterSecondTimer >= 0.25f;
    }

public:
    bool IsNewSecond();

private:
    void UpdateCalander();
};

extern AParkTime* g_850054;

#endif
