// ARoadPath (SimJP.exe): a path along the road points.
#ifndef AROADPATH_H
#define AROADPATH_H
#include "TObject.h"
#include "TVector.h"

class ARoadPoint;

struct ARoadPathNode
{
    /* 0x00 */ unsigned char m_unk00[0xC];
    /* 0x0C */ ARoadPoint* m_pRoadPoint;
};

using Toshi::TClass;
using Toshi::TObject;

class ARoadPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadPath)

public:
    virtual const ARoadPoint* GetLastRoadPoint();
    virtual const ARoadPoint* GetCurrentRoadPoint();

private:
    /* 0x04 */ unsigned char m_unk04[0x4];
    /* 0x08 */ ARoadPathNode* m_pCurrentNode;
    /* 0x0C */ ARoadPathNode* m_pLastNode;

public:
    virtual void DrawPath(const Toshi::TVector3& position);

private:
    /* 0x10 */ int m_iUnk10;

public:
    virtual bool IsLast() const;
};

#endif
