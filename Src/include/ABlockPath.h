// ABlockPath (SimJP.exe): a path laid out on the block grid.
#ifndef ABLOCKPATH_H
#define ABLOCKPATH_H
#include "TObject.h"
#include "TVector.h"

class ABlockPathNode
{
public:
    /* 0x00 */ unsigned char m_unk00[0xC];
    /* 0x0C */ Toshi::TVector2 m_oPosition;
    /* 0x14 */ ABlockPathNode* m_pNext;
};

extern unsigned int g_8b1528;

using Toshi::TClass;
using Toshi::TObject;

class ABlockPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABlockPath)

public:
    virtual void NoIntersections(bool noIntersections);
    virtual void Allow45DegreeTurns(bool allow);
    virtual Toshi::TVector2& GetCurrent();
    virtual Toshi::TVector3 GetCurrent(const Toshi::TVector3& offset);
    virtual Toshi::TVector2& GetNext();
    virtual bool IsLast() const;
    virtual bool Pop();
    virtual void Reset();
    virtual void DrawPath(const Toshi::TVector3& offset);
    static unsigned int BlockSize();

protected:
    virtual float SteepnessMultiplier();

private:
    /* 0x04 */ unsigned char m_unk04[0x30];
    /* 0x34 */ ABlockPathNode* m_pCurrent;
    /* 0x38 */ ABlockPathNode* m_pStart;
    /* 0x3C */ bool m_bAllow45DegreeTurns;
    /* 0x3D */ bool m_bNoIntersections;
};

#endif
