// AGeomRayIntersectResult (SimJP.exe): where a ray hits a collision shape.
#ifndef AGEOMRAYINTERSECTRESULT_H
#define AGEOMRAYINTERSECTRESULT_H
#include "TMath.h"
#include "TNodeList.h"
#include "TObject.h"

class AGeom;

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) AGeomRayIntersectResult : public Toshi::TObject, public Toshi::TNodeList<AGeomRayIntersectResult>::TNode
{
    TOSHI_DECLARE_CLASS(AGeomRayIntersectResult)

public:
    AGeomRayIntersectResult() : m_pGeom(0), m_fTime(Toshi::TMath::MAXFLOAT) {}

public:
    float GetTime() const;
    const AGeom* GetGeom() const;

public:
    void Set(const AGeom* geom, float time);

private:
    /* 0x10 */ const AGeom* m_pGeom;
    /* 0x14 */ float m_fTime;
};

#endif
