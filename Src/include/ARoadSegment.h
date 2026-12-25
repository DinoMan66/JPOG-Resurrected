// ARoadSegment (SimJP.exe): a stretch of road between two road points.
#ifndef AROADSEGMENT_H
#define AROADSEGMENT_H
#include "TObject.h"
#include "TManagedPtr.h"
#include "AUnitManager.h"
#include "TNodeList.h"
#include "TNodeWrapper.h"

class ARoadPoint;
class AUnit;
class AVisitorInterface;

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi { class TTerrainDecal; }

class ARoadSegment : public Toshi::TObject, public Toshi::TRefCountBase
{
    TOSHI_DECLARE_CLASS(ARoadSegment)

public:
    ARoadSegment();
    ARoadSegment(ARoadPoint* start, ARoadPoint* end);

public:
    enum FLAGS { };

    ARoadPoint* GetOtherEnd(const ARoadPoint* roadPoint) const;
    bool IsOneEnded();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetUserCount() const
    {
        return m_ucUserCount;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsEmpty() const
    {
        return m_ucUserCount == 0;
    }
    void DecrementUserCount();
    void IncrementUserCount();
    ARoadPoint* GetEnd(int index);
    bool GetFlag(FLAGS flag) const;
    void Draw(ARoadPoint* from);

protected:
    void SetFlag(FLAGS flag, bool enable);

private:
    /* 0x08 */ ARoadPoint* m_apEnds[2];
    /* 0x10 */ unsigned char m_ucUserCount;

    friend class ALODRoadSteer;
    friend class Toshi::TManagedPtr<ARoadSegment>;
public:

public:
    static const unsigned char MAX_USERS;
    float GetUserRatio() const;
private:
public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsFull() const
    {
        return MAX_USERS == m_ucUserCount;
    }
private:

public:
    ARoadPoint* GetOtherIntersection(const ARoadPoint& roadPoint) const;
    ARoadPoint* GetOtherIntersection(const ARoadPoint& roadPoint, int& end) const;

private:
    /* 0x14 */ Toshi::TNodeList<AUnitProxyNode> m_oNotifyUnits;       // name: caller (AddNotifyUnit)
    /* 0x24 */ Toshi::TTerrainDecal* m_pDecal;

public:
    void SetSegment(ARoadPoint *, ARoadPoint *);
    virtual ~ARoadSegment();
    void AddNotifyUnit(const AUnit& unit);
    AUnit* ChooseUnitOnSegment() const;
    AVisitorInterface* ChooseVisitorToDieOnSegment(AUnit* killer) const;
    void EjectAllUsers();

private:
    AUnit* GetRandomUnitFromList(const Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& units) const;
    void CullNonVisitorsFromList(Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& units) const;
};

#endif
