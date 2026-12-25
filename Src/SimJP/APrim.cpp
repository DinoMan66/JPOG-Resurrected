// APrim: a collision primitive.
#include "APrim.h"
#include "TNewDelete.h"

APrim::FindPrimRayIntersectFunc APrim::ms_apfnFindPrimRayIntersect[APrim::NUM_PRIMTYPES];
APrim::TestPrimIntersectFunc APrim::ms_aapfnTestPrimIntersect[APrim::NUM_PRIMTYPES][APrim::NUM_PRIMTYPES];

TOSHI_DEFINE_CLASS_FACTORY(APrim)

APrim::~APrim()
{
}

APrim::APrim(PrimType type) : m_ePrimType(type)
{
}

void __stdcall APrim::RegisterFindPrimRayIntersectFunc(PrimType type, FindPrimRayIntersectFunc func)
{
    ms_apfnFindPrimRayIntersect[type] = func;
}

void __stdcall APrim::RegisterTestPrimIntersectFunc(PrimType typeA, PrimType typeB, TestPrimIntersectFunc func)
{
    ms_aapfnTestPrimIntersect[typeA][typeB] = func;
}

bool __stdcall APrim::FindPrimIntersect(const APrim* primA, const ATransform* transformA,
                                        const APrim* primB, const ATransform* transformB,
                                        APrimIntersectResult& result)
{
    return Imp_FindPrimIntersect(primA, transformA, primB, transformB, &result);
}

APrim::APrim()
    : m_ePrimType(NUM_PRIMTYPES)
{
}
