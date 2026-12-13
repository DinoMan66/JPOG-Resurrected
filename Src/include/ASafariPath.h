// ASafariPath (SimJP.exe): one route of the safari rides.
#ifndef ASAFARIPATH_H
#define ASAFARIPATH_H
#include "TNodeList.h"
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

struct AGateNode : Toshi::TNodeList<AGateNode>::TNode
{
    /* 0x0C */ Toshi::TVector2 m_oPosition;
};

class ASafariPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASafariPath)

public:
    virtual bool IsLast() const;
    virtual void GateList_Reset();
    const Toshi::TVector2& GetGatePosition();
    const Toshi::TVector2& GetGateExitPosition();
    bool MustCreateGate();
    int GetLengthInUIBlocks();

public:
    static bool __stdcall DirectionIsNonDiagonal(const int& direction);

private:
    /* 0x04 */ unsigned char m_unk04[0x3C];
    /* 0x40 */ unsigned int m_uiLastKnownDirection;
    /* 0x44 */ int m_iLengthInUIBlocks;
    /* 0x48 */ bool m_bMustCreateGate;
    /* 0x4C */ Toshi::TVector2 m_oGateExitPosition;
    /* 0x54 */ Toshi::TVector2 m_oGatePosition;
    /* 0x5C */ int m_iCurrent;
    /* 0x60 */ unsigned char m_unk60[4];
    /* 0x64 */ int m_iCount;
    /* 0x68 */ unsigned char m_unk68[0x20];
    /* 0x88 */ Toshi::TNodeList<AGateNode> m_oGates;
    /* 0x98 */ unsigned char m_unk98[0x10];
    /* 0xA8 */ AGateNode* m_pCurrentGate;

public:
    unsigned int GetLastKnownDirection();
    virtual bool GateList_IsEmpty();
    virtual bool GateList_Pop();
    virtual Toshi::TVector2 GateList_GetCurrent();

private:
    class AWallUnitNode* GetWall(unsigned int x, unsigned int y);
};

#endif
