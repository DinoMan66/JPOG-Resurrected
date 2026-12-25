// AVisitorBehaviour (SimJP.exe): the behaviour of a visitor.
#ifndef AVISITORBEHAVIOUR_H
#define AVISITORBEHAVIOUR_H

#include "AInteriorNetworkNames.h"

class ARoadPoint;
class ARoadSegment;
class ASteer;
class AUnitBuilding;
class AUnitComponent;
class AVisitorInterface;
class AVisitorTemptationRef;

class AVisitorBehaviour
{
public:
    bool Create();
    void RoadPointInvalidated(class ARoadPoint* roadPoint);

private:
    void ProcessTemptations(const ARoadPoint& roadPoint, ASteer& steer, AVisitorInterface& visitor);
    void CalculateBuildingTemptations(AVisitorInterface& visitor, const AVisitorTemptationRef* const temptations, int count, const ARoadPoint& roadPoint,
                                      AUnitBuilding*& building, AUnitComponent*& component, AInteriorNetworkNames::NetworkTypes& networkType);
    void CalculateRoadTemptations(AVisitorInterface& visitor, const AVisitorTemptationRef* const temptations, int count, const ARoadSegment* segment,
                                  int& chosen);

    static AVisitorTemptationRef sm_aoBuildingDecisionTemptations[];
    static AVisitorTemptationRef sm_aoRoadDecisionTemptations[];

    /* 0x00 */ class ARoadPoint* m_apRoadPoints[2];

public:
    AVisitorBehaviour();

public:
    void Update(float, AVisitorInterface&, ASteer&);
};

#endif
