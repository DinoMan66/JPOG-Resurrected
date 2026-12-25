// AVisitorTemptationRef (SimJP.exe): where a visitor found something that tempts them.
#ifndef AVISITORTEMPTATIONREF_H
#define AVISITORTEMPTATIONREF_H

class ARoadPoint;
class ARoadSegment;
class AUnitBuilding;
class AVisitorTemptation;

class AVisitorTemptationRef
{
public:
    AVisitorTemptationRef();
    int GetDistance() const;
    ARoadPoint* GetRoadPoint() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ARoadSegment* GetRoadSegment() const
    {
        return m_pRoadSegment;
    }
    AUnitBuilding* GetBuilding() const;
    const AVisitorTemptation* GetTemptation() const;
    bool IsNullTemptation() const;

private:
    /* 0x00 */ const AVisitorTemptation* m_pTemptation;
    /* 0x04 */ AUnitBuilding* m_pBuilding;
    /* 0x08 */ ARoadSegment* m_pRoadSegment;
    /* 0x0C */ ARoadPoint* m_pRoadPoint;
    /* 0x10 */ int m_iDistance;

public:
    // In-class inlines: the original never calls them out of line.
    __declspec(dllexport) void AssignBuildingTemptation(const AVisitorTemptation* temptation, AUnitBuilding* building)
    {
        m_pTemptation = temptation;
        m_pBuilding = building;
        m_pRoadSegment = 0;
        m_pRoadPoint = 0;
        m_iDistance = 1;
    }
    __declspec(dllexport) void AssignRoadTemptation(const AVisitorTemptation* temptation, ARoadSegment* segment, ARoadPoint* point, int distance)
    {
        m_pTemptation = temptation;
        m_pBuilding = 0;
        m_pRoadSegment = segment;
        m_pRoadPoint = point;
        m_iDistance = distance;
    }
};

#endif
