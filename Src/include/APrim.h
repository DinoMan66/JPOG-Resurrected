// APrim (SimJP.exe): a collision primitive.
#ifndef APRIM_H
#define APRIM_H
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class APrimIntersectResult;
class ATransform;

class APrim : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APrim)

public:
    // the kinds of primitive, from the names of the intersection functions registered for each
    enum PrimType
    {
        PRIMTYPE_SPHERE,
        PRIMTYPE_BOX,
        PRIMTYPE_CAPSULE,
        PRIMTYPE_COMPOSITE,
        PRIMTYPE_PLUGIN,
        NUM_PRIMTYPES
    };

    class RayIntersectList;

    typedef bool (__stdcall *TestPrimIntersectFunc)(const APrim* primA, const ATransform* transformA,
                                                    const APrim* primB, const ATransform* transformB,
                                                    APrimIntersectResult* result);
    typedef float (__stdcall *FindPrimRayIntersectFunc)(const APrim* prim, const ATransform* transform,
                                                        const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                                        RayIntersectList& hits, float maxDistance, int maxHits);

    static void __stdcall InitialiseAllPrimStatics();
    static bool __stdcall TestPrimIntersect(const APrim* primA, const ATransform* transformA,
                                            const APrim* primB, const ATransform* transformB);
    static float __stdcall FindPrimRayIntersect(const APrim* prim, const ATransform* transform,
                                                const Toshi::TVector3& start, const Toshi::TVector3& direction, float maxDistance);
    static bool __stdcall FindPrimIntersect(const APrim* primA, const ATransform* transformA,
                                            const APrim* primB, const ATransform* transformB,
                                            APrimIntersectResult& result);

    __declspec(dllexport) PrimType GetPrimType() const { return m_ePrimType; }

private:
    /* 0x04 */ PrimType m_ePrimType;

public:
    virtual ~APrim();

public:
    __declspec(dllexport) APrim(const APrim& other) : Toshi::TObject(other), m_ePrimType(other.m_ePrimType) {}

private:
    APrim();

protected:
    APrim(PrimType type);

    static void __stdcall RegisterTestPrimIntersectFunc(PrimType typeA, PrimType typeB, TestPrimIntersectFunc func);
    static void __stdcall RegisterFindPrimRayIntersectFunc(PrimType type, FindPrimRayIntersectFunc func);
    static bool __stdcall Imp_FindPrimIntersect(const APrim* primA, const ATransform* transformA,
                                                const APrim* primB, const ATransform* transformB,
                                                APrimIntersectResult* result);

private:
    static bool __stdcall InitialiseStatic_Callback(Toshi::TClass* primClass, void* data);

    static bool __stdcall TestPrimIntersect_Sphere_Sphere(const APrim* primA, const ATransform* transformA,
                                                          const APrim* primB, const ATransform* transformB,
                                                          APrimIntersectResult* result);
    static bool __stdcall TestPrimIntersect_Sphere_Box(const APrim* primA, const ATransform* transformA,
                                                       const APrim* primB, const ATransform* transformB,
                                                       APrimIntersectResult* result);
    static bool __stdcall TestPrimIntersect_Sphere_Capsule(const APrim* primA, const ATransform* transformA,
                                                           const APrim* primB, const ATransform* transformB,
                                                           APrimIntersectResult* result);
    static bool __stdcall TestPrimIntersect_Composite_Prim(const APrim* primA, const ATransform* transformA,
                                                           const APrim* primB, const ATransform* transformB,
                                                           APrimIntersectResult* result);
    static bool __stdcall TestPrimIntersect_Plugin_Prim(const APrim* primA, const ATransform* transformA,
                                                        const APrim* primB, const ATransform* transformB,
                                                        APrimIntersectResult* result);

    static float __stdcall FindPrimRayIntersect_Sphere(const APrim* prim, const ATransform* transform,
                                                       const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                                       RayIntersectList& hits, float maxDistance, int maxHits);
    static float __stdcall FindPrimRayIntersect_Box(const APrim* prim, const ATransform* transform,
                                                    const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                                    RayIntersectList& hits, float maxDistance, int maxHits);
    static float __stdcall FindPrimRayIntersect_Capsule(const APrim* prim, const ATransform* transform,
                                                        const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                                        RayIntersectList& hits, float maxDistance, int maxHits);
    static float __stdcall FindPrimRayIntersect_Composite(const APrim* prim, const ATransform* transform,
                                                          const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                                          RayIntersectList& hits, float maxDistance, int maxHits);
    static float __stdcall FindPrimRayIntersect_Plugin(const APrim* prim, const ATransform* transform,
                                                       const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                                       RayIntersectList& hits, float maxDistance, int maxHits);

    static bool __stdcall Basic_Sphere_Sphere(const Toshi::TVector3& centreA, float radiusA,
                                              const Toshi::TVector3& centreB, float radiusB,
                                              APrimIntersectResult* result);

    // one function per primitive type, and one per pair of types (name: guess, from the register functions)
    static FindPrimRayIntersectFunc ms_apfnFindPrimRayIntersect[NUM_PRIMTYPES];
    static TestPrimIntersectFunc ms_aapfnTestPrimIntersect[NUM_PRIMTYPES][NUM_PRIMTYPES];
};

#endif
