// ARoadSegment (SimJP.exe): a stretch of road between two road points.
#ifndef AROADSEGMENT_H
#define AROADSEGMENT_H
#include "TObject.h"

class ARoadPoint;

using Toshi::TClass;
using Toshi::TObject;

class ARoadSegment : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadSegment)

public:
    enum FLAGS { };

    ARoadPoint* GetOtherEnd(const ARoadPoint* roadPoint) const;
    bool IsOneEnded();
    int GetUserCount() const;
    bool IsEmpty() const;
    void DecrementUserCount();
    void IncrementUserCount();
    ARoadPoint* GetEnd(int index);
    bool GetFlag(FLAGS flag) const;
    void Draw(ARoadPoint* from);

protected:
    void SetFlag(FLAGS flag, bool enable);

private:
    /* 0x04 */ unsigned char m_unk04[4];
    /* 0x08 */ ARoadPoint* m_apEnds[2];
    /* 0x10 */ unsigned char m_ucUserCount;

    friend class ALODRoadSteer;
public:

private:
    static unsigned char ms_ucMaxUsers;
public:
    float GetUserRatio() const;
private:
public:
    bool IsFull() const;
private:

public:
    ARoadPoint* GetOtherIntersection(const ARoadPoint& roadPoint) const;
    ARoadPoint* GetOtherIntersection(const ARoadPoint& roadPoint, int& end) const;
};

#endif
