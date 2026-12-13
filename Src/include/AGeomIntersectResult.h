// AGeomIntersectResult (SimJP.exe): where two collision shapes touch.
#ifndef AGEOMINTERSECTRESULT_H
#define AGEOMINTERSECTRESULT_H
#include "TObject.h"

class AGeom;

using Toshi::TClass;
using Toshi::TObject;

class AGeomIntersectResult : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGeomIntersectResult)

public:
    const AGeom* GetGeomB() const;
    const AGeom* GetGeomA() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x24];
    /* 0x28 */ const AGeom* m_pGeomA;
    /* 0x2C */ const AGeom* m_pGeomB;

public:
    void Set(const AGeom* geomA, const AGeom* geomB);
};

#endif
