// AUnitOrder (SimJP.exe): an order given to a unit.
#ifndef AUNITORDER_H
#define AUNITORDER_H
#include "TLString.h"
#include "TPString.h"

class AUnitOrder
{
public:
    enum Type { };

    Type GetType() const;
    Toshi::TLString GetLabel() const;
    Toshi::TPCString GetName() const;

private:
    /* 0x00 */ unsigned char m_unk00[0xC];
    /* 0x0C */ Type m_eType;
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ Toshi::TLString m_oLabel;
};

#endif
