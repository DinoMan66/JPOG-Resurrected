// AGeomRayIntersectResult (SimJP.exe): where a ray hits a collision shape.
#ifndef AGEOMRAYINTERSECTRESULT_H
#define AGEOMRAYINTERSECTRESULT_H
#include "TObject.h"

class AGeom;

using Toshi::TClass;
using Toshi::TObject;

class AGeomRayIntersectResult : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGeomRayIntersectResult)

public:
    float GetTime() const;
    const AGeom* GetGeom() const;

public:
    void Set(const AGeom* geom, float time);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ const AGeom* m_pGeom;
    /* 0x14 */ float m_fTime;
};

#endif
