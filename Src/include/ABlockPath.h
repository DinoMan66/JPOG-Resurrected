// ABlockPath (SimJP.exe): a path laid out on the block grid.
#ifndef ABLOCKPATH_H
#define ABLOCKPATH_H
#include "TObject.h"
#include "TVector.h"
#include "TNodeList.h"

class ABlockPathNode : public Toshi::TNodeList<ABlockPathNode>::TNode
{
public:
    ~ABlockPathNode()       // list node: the original deletes it through a deleting destructor
    {
    }

    /* 0x0C */ Toshi::TVector2 m_oPosition;
    /* 0x14 */ ABlockPathNode* m_pNextOnPath;        // name: caller (Pop)
    /* 0x18 */ unsigned char m_unk18[0x8];
    /* 0x20 */ float m_fCost;                       // name: caller (InsertIntoOpenList sorts by it)
};

using Toshi::TClass;
using Toshi::TObject;

class ABlockPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABlockPath)

public:
    ABlockPath();
    virtual ~ABlockPath();

public:
    static unsigned int BlockSize();
    static void __stdcall MakePositionValid(Toshi::TVector2& position, unsigned int blockSize);
    static const Toshi::TVector2 m_avDir[];     // the eight directions


protected:
    static const unsigned int sm_uiRoadBlockSize;
    static unsigned int sm_uiBlockSize;

    /* 0x04 */ Toshi::TVector2 m_unk04;
    /* 0x0C */ Toshi::TVector2 m_oGoal;                          // name: caller (AStarHeuristic)
    /* 0x14 */ Toshi::TNodeList<ABlockPathNode> m_oOpenList;     // name: caller (InsertIntoOpenList)
    /* 0x24 */ Toshi::TNodeList<ABlockPathNode> m_oClosedList;   // name: caller (IsInClosed)
    /* 0x34 */ ABlockPathNode* m_pCurrent;
    /* 0x38 */ ABlockPathNode* m_pStart;
    /* 0x3C */ bool m_bAllow45DegreeTurns;
    /* 0x3D */ bool m_bNoIntersections;

public:
    bool IsObstructed(Toshi::TVector2& position);

    // virtual functions in the original vtable order
public:
    virtual void DrawPath(const Toshi::TVector3& offset);
    virtual void Reset();
    virtual bool Pop();
    virtual bool IsLast() const;
    virtual Toshi::TVector2& GetCurrent();
    virtual Toshi::TVector3 GetCurrent(const Toshi::TVector3& offset);
    virtual Toshi::TVector2& GetNext();
    virtual void Allow45DegreeTurns(bool allow);
    virtual void NoIntersections(bool noIntersections);
protected:
    virtual float AStarHeuristic(Toshi::TVector2 const &);
    virtual bool IsPositionObstructed(Toshi::TVector2 &, unsigned int, unsigned int, bool);
    virtual bool IsDiagonalPositionValid(Toshi::TVector2 &);
    virtual float SteepnessMultiplier();
    virtual float StraightLineDistance(Toshi::TVector2 const &, Toshi::TVector2 const &);

protected:
    void InsertIntoOpenList(ABlockPathNode* node);

protected:
    Toshi::TNodeList<ABlockPathNode>::Iterator IsInOpen(const Toshi::TVector2& position);

protected:
    Toshi::TNodeList<ABlockPathNode>::Iterator IsInClosed(const Toshi::TVector2& position);
};

#endif
