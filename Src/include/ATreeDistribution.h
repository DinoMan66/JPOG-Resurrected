// ATreeDistribution (SimJP.exe): how trees are spread over an area.
#ifndef ATREEDISTRIBUTION_H
#define ATREEDISTRIBUTION_H
#include "TObject.h"
#include "TCString.h"

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) ATreeDistribution : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATreeDistribution)

public:
    short ToInt(char* text);
    class AType1Trees
    {
    public:
        AType1Trees();
        ~AType1Trees();

        /* 0x00 */ float m_fX;
        /* 0x04 */ float m_fZ;
        /* 0x08 */ unsigned short m_unk08;
        /* 0x0C */ float m_unk0C;
        /* 0x10 */ float m_unk10;
    };
    class AType2Trees
    {
    public:
        AType2Trees();
        ~AType2Trees();

        /* 0x00 */ float m_fX;
        /* 0x04 */ float m_fZ;
        /* 0x08 */ float m_unk08;
        /* 0x0C */ float m_unk0C;
    };

    // The trees that stand in one square of the grid
    class ASquare
    {
    public:
        /* 0x00 */ unsigned short m_usFirstPoint;
        /* 0x02 */ unsigned short m_usNumPoints;
    };
    ATreeDistribution();
    virtual ~ATreeDistribution();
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
    /* 0x10 */ char* m_unk10;
    /* 0x14 */ ASquare* m_pType1Squares;
    /* 0x18 */ ASquare* m_pType2Squares;
    /* 0x1C */ bool m_bUnk1C;
    /* 0x20 */ int m_unk20;
    /* 0x24 */ int m_unk24;
    /* 0x28 */ float m_fUnk28;
    /* 0x2C */ float m_fUnk2C;
    /* 0x30 */ float m_fUnk30;
    /* 0x34 */ float m_fUnk34;
    /* 0x38 */ unsigned short m_usNumSquares;     // on one side of the grid
    /* 0x3A */ unsigned char m_ucMinX;            // the region that is searched, in squares
    /* 0x3B */ unsigned char m_ucMinY;
    /* 0x3C */ unsigned char m_ucMaxX;
    /* 0x3D */ unsigned char m_ucMaxY;
    /* 0x3E */ unsigned char m_ucSquareX;
    /* 0x3F */ unsigned char m_ucSquareY;
    /* 0x40 */ unsigned short m_usSquarePoint;
    /* 0x42 */ unsigned short m_usNumSquarePoints;
    /* 0x44 */ unsigned short m_usSquareShift;
    /* 0x46 */ unsigned short m_unk46;
    /* 0x48 */ unsigned short m_usSquareMask;
    /* 0x4C */ char* m_pText;                     // name: caller (SkipLine)

public:
    bool Create(Toshi::TCString);
    void Destroy();

public:
    AType1Trees * GetNextType1PointInRegion();
    AType2Trees * GetNextType2PointInRegion();

private:
    void SwapType1Tree(int, int);
    void SwapType2Tree(int, int);

public:
    void SkipLine();
    AType1Trees * GetType1PointInRegion(unsigned int, unsigned int, unsigned int, unsigned int);
    AType2Trees * GetType2PointInRegion(unsigned int, unsigned int, unsigned int, unsigned int);
    AType1Trees * GetType1PointFromUISquare(unsigned int, unsigned int);
    AType2Trees * GetType2PointFromUISquare(unsigned int, unsigned int);

private:
    void SkipRead(char*& text);
};

#endif
