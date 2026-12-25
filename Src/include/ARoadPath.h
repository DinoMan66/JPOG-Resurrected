// ARoadPath (SimJP.exe): a path along the road points.
#ifndef AROADPATH_H
#define AROADPATH_H
#include "TObject.h"
#include "TVector.h"
#include "TNodeList.h"

class ARoadPoint;
class ARoadSegment;
class ASaveData;

// One step of a path: the road point to drive to.   name: guess
struct ARoadPathStep : public Toshi::TNodeList<ARoadPathStep>::TNode
{
    ARoadPathStep(const ARoadPoint* roadPoint) : m_pRoadPoint(roadPoint) {}
    // declared: the original deletes steps through a scalar deleting destructor (ARoadPath::~ARoadPath)
    ~ARoadPathStep() {}

    /* 0x0C */ const ARoadPoint* m_pRoadPoint;
};

// A road point that the path search has reached.
class ARoadPathNode : public Toshi::TNodeList<ARoadPathNode>::TNode
{
public:
    ARoadPathNode() : m_unk28(true), m_unk29(false) {}
    // declared: the original deletes nodes through a scalar deleting destructor (ARoadPath::Initialise)
    ~ARoadPathNode() {}

    /* 0x0C */ ARoadPathNode* m_pParent;
    /* 0x10 */ ARoadSegment* m_pSegment;            // the segment that leads here from the parent
    /* 0x14 */ const ARoadPoint* m_pRoadPoint;
    /* 0x18 */ float m_fCost;                       // the number of segments from the start
    /* 0x1C */ int m_unk1C[3];
    /* 0x28 */ bool m_unk28;
    /* 0x29 */ bool m_unk29;
};

using Toshi::TClass;
using Toshi::TObject;

class ARoadPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadPath)

public:
    ARoadPath();
    virtual ~ARoadPath();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);


private:
    // The road points still to visit; the head is the current one.
    /* 0x04 */ Toshi::TNodeList<ARoadPathStep> m_oPath;

    // virtual functions in the original vtable order
public:
    virtual void DrawPath(const Toshi::TVector3& position);
    virtual bool Pop();
    virtual bool IsLast() const;
    virtual Toshi::TVector3 GetCurrent(Toshi::TVector3 const &);
    virtual const ARoadPoint* GetCurrentRoadPoint();
    virtual const ARoadPoint* GetLastRoadPoint();

private:
    Toshi::TNodeList<ARoadPathNode>::Iterator IsInOpen(const ARoadPoint* point, Toshi::TNodeList<ARoadPathNode>& nodes);
    Toshi::TNodeList<ARoadPathNode>::Iterator IsInClosed(const ARoadPoint* point, Toshi::TNodeList<ARoadPathNode>& nodes);
    void InsertIntoOpenList(ARoadPathNode* node, Toshi::TNodeList<ARoadPathNode>& nodes);
    void CreatePath(ARoadPathNode& lastNode);
    void Push(const ARoadPoint& roadPoint);

public:
    bool Initialise(ARoadPoint const &, unsigned char);
    bool Initialise(ARoadPoint const &, ARoadPoint const &);
    bool DoesContainRoadPoint(ARoadPoint const *) const;
};

#endif
