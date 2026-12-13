// AParkTime: the park clock and calendar.
#include "AParkTime.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParkTime)

Toshi::TEmitter<AParkTime, AParkTime::CalendarEvent>& AParkTime::GetCalendarEmitter()
{
    return m_oCalendarEmitter;
}

bool AParkTime::IsNewMonth()
{
    return m_bNewMonth;
}

unsigned int AParkTime::GetCalanderMonth() const
{
    return m_uiMonth;
}

unsigned int AParkTime::GetCalanderYear() const
{
    return m_uiYear;
}

float AParkTime::GetOpenParkTime() const
{
    return m_fOpenParkTime;
}

float AParkTime::GetTotalGameYears() const
{
    return m_fTotalParkTime * g_8b2ce8;
}

float AParkTime::GetTotalGameMonths() const
{
    return m_fTotalParkTime * g_8b2cec;
}

float AParkTime::GetTotalGameWeeks() const
{
    return m_fTotalParkTime * g_8b2cf0;
}

float AParkTime::GetTotalGameDays() const
{
    return m_fTotalParkTime * g_8b2cf4;
}

bool AParkTime::IsNewQuarterSecond()
{
    if (m_fQuarterSecondTimer < 0.25f)
    {
        return true;
    }
    return false;
}

bool AParkTime::IsNewSecond()
{
    if (m_fSecondTimer < 1.0f)
    {
        return true;
    }
    return false;
}

int AParkTime::CalendarEvent::GetYear()
{
    return m_iYear;
}

AParkTime::CalendarEvent& AParkTime::CalendarEvent::operator=(const CalendarEvent& other)
{
    m_iMonth = other.m_iMonth;
    m_iYear = other.m_iYear;
    return *this;
}

int AParkTime::CalendarEvent::GetMonth()
{
    return m_iMonth;
}

void AParkTime::Create()
{
    CalendarEvent event;
    event.m_iMonth = m_uiMonth;
    event.m_iYear = m_uiYear;
    m_oCalendarEmitter.Throw(event);
}

AParkTime::CalendarEvent::CalendarEvent(int month, int year)
{
    m_iMonth = month;
    m_iYear = year;
}
