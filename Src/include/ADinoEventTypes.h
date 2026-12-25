// ADinoEventTypes (SimJP.exe): only the empty destructor is written so far.
#ifndef ADINOEVENTTYPES_H
#define ADINOEVENTTYPES_H
#include "TCString.h"

class ADinoEventTypes
{
public:
    enum EDINO_EVENT_TYPES { };
    static int __stdcall GetEventID(const Toshi::TWString& name, int index);
    static int __stdcall GetEventID(EDINO_EVENT_TYPES type, int index);
    ~ADinoEventTypes();

public:
    ADinoEventTypes& operator=(ADinoEventTypes const&);

public:
    ADinoEventTypes();

public:
    static const Toshi::TWString& __stdcall GetName(EDINO_EVENT_TYPES type, int index);
    static Toshi::TWString ms_aoNames[];
};

#endif
