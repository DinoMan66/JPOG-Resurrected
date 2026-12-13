// ADinoEventTypes (SimJP.exe)
#include "ADinoEventTypes.h"

extern const int g_d348c0[][2];

ADinoEventTypes::~ADinoEventTypes()
{
}

ADinoEventTypes& ADinoEventTypes::operator=(ADinoEventTypes const&)
{
    return *this;
}

int ADinoEventTypes::GetEventID(EDINO_EVENT_TYPES type, int index)
{
    return g_d348c0[type][index];
}

ADinoEventTypes::ADinoEventTypes()
{
}

const Toshi::TWString& __stdcall ADinoEventTypes::GetName(EDINO_EVENT_TYPES type, int index)
{
    return ms_aoNames[type];
}
