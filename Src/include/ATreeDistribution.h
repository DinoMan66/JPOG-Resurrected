// ATreeDistribution (SimJP.exe): how trees are spread over an area.
#ifndef ATREEDISTRIBUTION_H
#define ATREEDISTRIBUTION_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ATreeDistribution : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATreeDistribution)

public:
    class AType1Trees
    {
    public:
        /* 0x00 */ unsigned char m_unk00[0x14];
    };
    class AType2Trees
    {
    public:
        /* 0x00 */ unsigned char m_unk00[0x10];
    };
    AType1Trees* GetNextType1PointFromUISquare();
    AType2Trees* GetNextType2PointFromUISquare();

public:
    unsigned short GetNumberOfType2Points();
    unsigned short GetNumberOfType1Points();

private:
    /* 0x04 */ AType1Trees* m_pType1Points;
    /* 0x08 */ AType2Trees* m_pType2Points;
    /* 0x0C */ unsigned short m_usNumType1Points;
    /* 0x0E */ unsigned short m_usNumType2Points;
    /* 0x10 */ unsigned char m_unk10[0x30];
    /* 0x40 */ unsigned short m_usSquarePoint;
    /* 0x42 */ unsigned short m_usNumSquarePoints;
};

#endif
