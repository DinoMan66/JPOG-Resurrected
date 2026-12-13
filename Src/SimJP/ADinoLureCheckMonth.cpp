// ADinoLureComponent: whether the lure has run for the given number of months.
#include "ADinoLureComponent.h"
#include "AParkTime.h"

bool ADinoLureComponent::CheckMonth(const unsigned int& month, const unsigned int& lureMonth, const unsigned int& monthLimit,
    unsigned int& monthsElapsed)
{
    unsigned int year = g_850054->m_uiYear;
    if (year > m_uiEmitYear)
    {
        if (year - m_uiEmitYear <= 1)
        {
            monthsElapsed = lureMonth - month + 11;
            if (monthsElapsed >= monthLimit)
                return true;
        }
        else
        {
            monthsElapsed = 11;
            return true;
        }
    }
    else if (year == m_uiEmitYear)
    {
        monthsElapsed = month - lureMonth;
        if (monthsElapsed >= monthLimit)
            return true;
    }
    return false;
}
