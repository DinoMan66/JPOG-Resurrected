// ASafariPath (SimJP.exe): one route of the safari rides.
#ifndef ASAFARIPATH_H
#define ASAFARIPATH_H
#include "ABlockPath.h"
#include "TNodeList.h"
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

struct AGateNode : Toshi::TNodeList<AGateNode>::TNode
{
    ~AGateNode() {}

    /* 0x0C */ Toshi::TVector2 m_oPosition;
};

class ASafariPath : public ABlockPath
{
    TOSHI_DECLARE_CLASS(ASafariPath)

public:
    ASafariPath();
    virtual ~ASafariPath();
    bool Initialise(const Toshi::TVector2& from, const Toshi::TVector2& to, Toshi::TVector2& end, float width, unsigned int direction,
                    unsigned int flags, bool allowGates);
    static Toshi::TVector2 __stdcall HeadingFromDirection(const int& direction);
    static unsigned int __stdcall DetermineDirectionFromFacing(const Toshi::TVector2& facing);

    // One corner of the path
    class ASafariPathNode : public Toshi::TNodeList<ASafariPathNode>::TNode
    {
    public:
        ASafariPathNode();

        /* 0x0C */ Toshi::TVector2 m_oPosition;
        /* 0x14 */ Toshi::TVector2 m_aoNextPositions[8];     // name: guess (MoveToFenceValid)
        /* 0x54 */ int m_aiDirections[5];
    };

public:
    virtual bool IsLast() const;
    virtual void GateList_Reset();
    const Toshi::TVector2& GetGatePosition();
    const Toshi::TVector2& GetGateExitPosition();
    bool MustCreateGate();
    // In-class inline: the original never calls it out of line (ASafariNetwork::CreateRoad).
    __declspec(dllexport) int GetLengthInUIBlocks()
    {
        return m_iLengthInUIBlocks;
    }
    float GetLengthInMeters();

public:
    int GetDirectionPerpendicularToFence(const Toshi::TVector2& fence, const Toshi::TVector2& direction);
    static bool __stdcall DirectionIsNonDiagonal(const int& direction);

private:
    bool ValidateDirection(unsigned int from, unsigned int to);

    /* 0x40 */ unsigned int m_uiLastKnownDirection;
    /* 0x44 */ int m_iLengthInUIBlocks;
    /* 0x48 */ bool m_bMustCreateGate;
    /* 0x4C */ Toshi::TVector2 m_oGateExitPosition;
    /* 0x54 */ Toshi::TVector2 m_oGatePosition;
    /* 0x5C */ Toshi::TNodeList<ASafariPathNode>::Iterator m_oCurrent;
    /* 0x60 */ Toshi::TNodeList<ASafariPathNode> m_oPath;
    /* 0x70 */ Toshi::TNodeList<ASafariPathNode> m_oFreeNodes;      // name: guess (the constructor fills it with 15 nodes)
    /* 0x80 */ unsigned char m_unk80[0x8];
    /* 0x88 */ Toshi::TNodeList<AGateNode> m_oGates;
    /* 0x98 */ Toshi::TNodeList<AGateNode> m_oFreeGates;        // name: guess
    /* 0xA8 */ AGateNode* m_pCurrentGate;

public:
    __declspec(dllexport) unsigned int GetLastKnownDirection()
    {
        return m_uiLastKnownDirection;
    }
    virtual bool GateList_IsEmpty();
    virtual bool GateList_Pop();
    virtual Toshi::TVector2 GateList_GetCurrent();

private:
    class AWallUnitNode* GetWall(unsigned int x, unsigned int y);

private:
    /* 0xAC */ Toshi::TVector2 m_oCurrentPosition;
    /* 0xB4 */ Toshi::TVector2 m_oNextPosition;

public:
    virtual void Reset();

public:
    virtual bool Pop();

public:
    virtual Toshi::TVector2 & GetCurrent();

public:
    virtual Toshi::TVector3 GetCurrent(Toshi::TVector3 const &);

public:
    virtual Toshi::TVector2 & GetNext();

private:
    virtual bool IsDiagonalPositionValid(Toshi::TVector2 &);

private:
    virtual bool FindPath(Toshi::TVector2 const &, Toshi::TVector2 const &, Toshi::TVector2 &, float, unsigned int, unsigned int, bool);

private:
    virtual bool IsGate(unsigned int, unsigned int);

private:
    bool CanPlaceGate(AWallUnitNode* post);

private:
    bool MoveToFenceValid(ASafariPathNode*, const int&, const int&);
};

#endif
