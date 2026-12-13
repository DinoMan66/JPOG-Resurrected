// AVisitorBehaviour (SimJP.exe): the behaviour of a visitor.
#ifndef AVISITORBEHAVIOUR_H
#define AVISITORBEHAVIOUR_H

class AVisitorBehaviour
{
public:
    bool Create();
    void RoadPointInvalidated(class ARoadPoint* roadPoint);

private:
    /* 0x00 */ class ARoadPoint* m_apRoadPoints[2];

public:
    AVisitorBehaviour();
};

#endif
