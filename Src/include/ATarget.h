// ATarget (SimJP.exe): something a unit or the player can aim at.
#ifndef ATARGET_H
#define ATARGET_H
#include "TObject.h"
#include "TVector.h"

class ATargetController;

using Toshi::TClass;
using Toshi::TObject;

class AUnit;
class AGeom;

class ATarget : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATarget)

public:
    int GetTargetType();
    const Toshi::TVector3& GetTargettedTerrain();
    Toshi::TVector2 GetTargettedTerrain2D();
    AUnit* GetTargettedUnit(AUnit* ignore, const AGeom** geom, Toshi::TVector3* position);
    AUnit* GetTargettedUnitPrecise(AUnit* ignore, const AGeom** geom, Toshi::TVector3* position);
    void ClearTargetController();
    void SetTargetController(const ATargetController& controller);

private:
    /* 0x04 */ unsigned char m_unk04[0x48];
    /* 0x4C */ int m_iTargetType;
    /* 0x50 */ const ATargetController* m_pTargetController;
};

#endif
