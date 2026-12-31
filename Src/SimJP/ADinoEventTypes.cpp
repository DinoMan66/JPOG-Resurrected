// ADinoEventTypes (SimJP.exe)
#include "ADinoEventTypes.h"

ADinoEventTypes::~ADinoEventTypes()
{
}

ADinoEventTypes& ADinoEventTypes::operator=(ADinoEventTypes const&)
{
    return *this;
}

int ADinoEventTypes::GetEventID(EDINO_EVENT_TYPES type, int index)
{
    return ms_aeDinoEvent[type][index];
}

ADinoEventTypes::ADinoEventTypes()
{
}

const Toshi::TWString& __stdcall ADinoEventTypes::GetName(EDINO_EVENT_TYPES type, int index)
{
    return ms_acsDinoEventNames[type];
}

// -1 when no event has the name
int ADinoEventTypes::GetEventID(const Toshi::TWString& name, int index)
{
    for (int i = 0; i < 6; i++)
    {
        if (ms_acsDinoEventNames[i] == name)
        {
            return ms_aeDinoEvent[i][index];
        }
    }
    return -1;
}
