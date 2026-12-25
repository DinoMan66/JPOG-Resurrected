// ATarget (SimJP.exe): something a unit or the player can aim at.
#ifndef ATARGET_H
#define ATARGET_H
#include "TObject.h"
#include "TTask.h"
#include "TVector.h"

class ATargetController;

using Toshi::TClass;
using Toshi::TObject;

class AUnit;
class AGeom;

class ATarget : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ATarget)
    friend class AUnitSelection;

public:
    int GetTargetType();
    const Toshi::TVector3& GetTargettedTerrain();
    Toshi::TVector2 GetTargettedTerrain2D();
    AUnit* GetTargettedUnit(AUnit* ignore, const AGeom** geom, Toshi::TVector3* position);
    AUnit* GetTargettedUnitPrecise(AUnit* ignore, const AGeom** geom, Toshi::TVector3* position);
    void ClearTargetController();
    void SetTargetController(const ATargetController& controller);
    void SetTargetPoint(const Toshi::TVector3& point);
    void SetTargetRay(const Toshi::TVector3& origin, const Toshi::TVector3& direction);
    void SetTargetUnit(AUnit* unit);

    ATarget();
    virtual ~ATarget();

public:
    virtual bool OnCreate();
    virtual bool OnUpdate(float deltaTime);

private:
    AUnit* GetUnitForPosition(AUnit* ignore);
    AUnit* GetUnitForRayIntersection(AUnit* ignore, const AGeom** geom, Toshi::TVector3* position);

    /* 0x24 */ Toshi::TVector3 m_oPosition;    // the point aimed at, or the ray's origin
    /* 0x30 */ Toshi::TVector3 m_oDirection;   // the ray's direction
    /* 0x3C */ Toshi::TVector3 m_oUnk3C;       // set together with m_oPosition when a unit is targeted; placeholder name
    /* 0x48 */ bool m_bTargetIsUnit;
    /* 0x4C */ int m_iTargetType;
    /* 0x50 */ const ATargetController* m_pTargetController;

protected:
    static const float scm_fUnitCompareRadius;
};

#endif
