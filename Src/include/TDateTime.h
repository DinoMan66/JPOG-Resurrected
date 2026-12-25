// Toshi::TDateTime - local wall-clock time (the functions live in TKernelInterface.dll).
#ifndef TDATETIME_H
#define TDATETIME_H
#include "TObject.h"

namespace Toshi {

struct TDateTime
{
    // the date as year/month/day and the time as hour/minute/second, in two words
    TOSHI_API void Pack(unsigned int& date, unsigned int& time);
    TOSHI_API void UnPack(unsigned int& date, unsigned int& time);

    /* 0x0 */ unsigned short year;
    /* 0x2 */ unsigned char month;
    /* 0x3 */ unsigned char hour;
    /* 0x4 */ unsigned char minute;
    /* 0x5 */ unsigned char second;
    /* 0x6 */ unsigned char day;
};

} // namespace Toshi

#endif
