// AParkTime: the park clock and calendar.
#include "AParkTime.h"
#include "AParkManager.h"
#include "ASaveData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParkTime)

// The park opens in January 2000
AParkTime::AParkTime()
    : m_fOpenParkTime(0.0f),
      m_fTotalParkTime(0.0f),
      m_uiYear(2000),
      m_uiMonth(0),
      m_fCalMonthChange(AParkManager::GAMEMONTHS_TO_ACTUALSECONDS),
      m_fSecondTimer(0.0f),
      m_fQuarterSecondTimer(0.0f),
      m_oCalendarEmitter(this)
{
}

Toshi::TEmitter<AParkTime, AParkTime::CalendarEvent>& AParkTime::GetCalendarEmitter()
{
    return m_oCalendarEmitter;
}

bool AParkTime::IsNewMonth()
{
    return m_bNewMonth;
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
    return m_fQuarterSecondTimer >= 0.25f;
}

bool AParkTime::IsNewSecond()
{
    return m_fSecondTimer >= 1.0f;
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

AParkTime::CalendarEvent::CalendarEvent(int month, int year)
{
    m_iMonth = month;
    m_iYear = year;
}

// A park saved as a mission is saved with a fresh calendar, so that the mission starts in January 2000.
bool AParkTime::Serialise(ASaveData& data)
{
    if (AParkManager::GetParkManager()->SaveAsMission() != true)
    {
        data.PutValue("OpenParkTime", m_fOpenParkTime);
        data.PutValue("TotalParkTime", m_fTotalParkTime);
        data.PutValue("CurrentGameYear", m_uiYear);
        data.PutValue("CurrentGameMonth", m_uiMonth);
        data.PutValue("CalMonthChange", m_fCalMonthChange);
        data.PutValue("NewMonth", m_bNewMonth);
        data.PutValue("SecondTime", m_fSecondTimer);
    }
    else
    {
        data.PutValue("OpenParkTime", m_fOpenParkTime);
        data.PutValue("TotalParkTime", m_fTotalParkTime);
        data.PutValue("CurrentGameYear", 2000);
        data.PutValue("CurrentGameMonth", 0);
        data.PutValue("CalMonthChange", AParkManager::GAMEMONTHS_TO_ACTUALSECONDS + m_fTotalParkTime);
        data.PutValue("NewMonth", false);
        data.PutValue("SecondTime", m_fSecondTimer);
    }
    return true;
}

// The quarter-second timer is not saved: it is rebuilt from the second timer. Listeners then hear the loaded date.
bool AParkTime::Deserialise(ASaveData& data)
{
    data.GetValue("OpenParkTime", m_fOpenParkTime);
    data.GetValue("TotalParkTime", m_fTotalParkTime);
    data.GetValue("CurrentGameYear", m_uiYear);
    data.GetValue("CurrentGameMonth", m_uiMonth);
    data.GetValue("CalMonthChange", m_fCalMonthChange);
    data.GetValue("NewMonth", m_bNewMonth);
    data.GetValue("SecondTime", m_fSecondTimer);
    float quarterSecondTimer = m_fSecondTimer;
    while (quarterSecondTimer > 0.25f)
        quarterSecondTimer -= 0.25f;
    m_fQuarterSecondTimer = quarterSecondTimer;
    Create();
    return true;
}

// Placed after Deserialise, which has this body inline in the original.
void AParkTime::Create()
{
    CalendarEvent event;
    event.m_iMonth = m_uiMonth;
    event.m_iYear = m_uiYear;
    m_oCalendarEmitter.Throw(event);
}

void AParkTime::UpdateCalander()
{
    m_uiMonth++;
    if (m_uiMonth == 12)
    {
        m_uiMonth = 0;
        m_uiYear++;
    }
    m_fCalMonthChange = AParkManager::GAMEMONTHS_TO_ACTUALSECONDS + m_fTotalParkTime;
    CalendarEvent event;
    event.m_iMonth = m_uiMonth;
    event.m_iYear = m_uiYear;
    m_oCalendarEmitter.Throw(event);
}
