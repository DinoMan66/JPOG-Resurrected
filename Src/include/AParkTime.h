// AParkTime (SimJP.exe): the park clock and calendar.
#ifndef APARKTIME_H
#define APARKTIME_H
#include "TObject.h"

extern float g_8b2ce8;
extern float g_8b2cec;
extern float g_8b2cf0;
extern float g_8b2cf4;

using Toshi::TClass;
using Toshi::TObject;

class AParkTime : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkTime)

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
    unsigned int GetCalanderMonth() const;
    unsigned int GetCalanderYear() const;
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

private:
    /* 0x04 */ float m_fOpenParkTime;
    /* 0x08 */ float m_fTotalParkTime;
    /* 0x0C */ unsigned int m_uiYear;
    /* 0x10 */ unsigned int m_uiMonth;
    /* 0x14 */ unsigned char m_unk14[4];
    /* 0x18 */ bool m_bNewMonth;
    /* 0x1C */ float m_fSecondTimer;
    /* 0x20 */ float m_fQuarterSecondTimer;
    /* 0x24 */ Toshi::TEmitter<AParkTime, CalendarEvent> m_oCalendarEmitter;

public:
    bool IsNewQuarterSecond();

public:
    bool IsNewSecond();
};

extern AParkTime* g_850054;

#endif
