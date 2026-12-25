// APrim: intersection tests between primitives, dispatched on the types of the two primitives.
#include "APrim.h"
#include "APrimSphere.h"
#include "ATransform.h"
#include "TVector.h"

// What an intersection test reports back (only the members used here are known).
class APrimIntersectResult
{
    friend class APrim;

private:
    /* 0x00 */ unsigned char m_unk00[4];
    /* 0x04 */ bool m_bSwapped;                 // the test ran with the two primitives exchanged (name: guess)
};

void __stdcall APrim::InitialiseStatic()
{
    RegisterTestPrimIntersectFunc(PRIMTYPE_SPHERE, PRIMTYPE_SPHERE, TestPrimIntersect_Sphere_Sphere);
    RegisterTestPrimIntersectFunc(PRIMTYPE_SPHERE, PRIMTYPE_BOX, TestPrimIntersect_Sphere_Box);
    RegisterTestPrimIntersectFunc(PRIMTYPE_SPHERE, PRIMTYPE_CAPSULE, TestPrimIntersect_Sphere_Capsule);

    RegisterTestPrimIntersectFunc(PRIMTYPE_COMPOSITE, PRIMTYPE_SPHERE, TestPrimIntersect_Composite_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_COMPOSITE, PRIMTYPE_BOX, TestPrimIntersect_Composite_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_COMPOSITE, PRIMTYPE_CAPSULE, TestPrimIntersect_Composite_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_COMPOSITE, PRIMTYPE_COMPOSITE, TestPrimIntersect_Composite_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_COMPOSITE, PRIMTYPE_PLUGIN, TestPrimIntersect_Composite_Prim);

    RegisterTestPrimIntersectFunc(PRIMTYPE_PLUGIN, PRIMTYPE_SPHERE, TestPrimIntersect_Plugin_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_PLUGIN, PRIMTYPE_BOX, TestPrimIntersect_Plugin_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_PLUGIN, PRIMTYPE_CAPSULE, TestPrimIntersect_Plugin_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_PLUGIN, PRIMTYPE_COMPOSITE, TestPrimIntersect_Plugin_Prim);
    RegisterTestPrimIntersectFunc(PRIMTYPE_PLUGIN, PRIMTYPE_PLUGIN, TestPrimIntersect_Plugin_Prim);

    RegisterFindPrimRayIntersectFunc(PRIMTYPE_SPHERE, FindPrimRayIntersect_Sphere);
    RegisterFindPrimRayIntersectFunc(PRIMTYPE_BOX, FindPrimRayIntersect_Box);
    RegisterFindPrimRayIntersectFunc(PRIMTYPE_CAPSULE, FindPrimRayIntersect_Capsule);
    RegisterFindPrimRayIntersectFunc(PRIMTYPE_COMPOSITE, FindPrimRayIntersect_Composite);
    RegisterFindPrimRayIntersectFunc(PRIMTYPE_PLUGIN, FindPrimRayIntersect_Plugin);
}

// Only one order of each pair of types is registered, so the pair is looked up both ways round.
bool __stdcall APrim::TestPrimIntersect(const APrim* primA, const ATransform* transformA,
                                        const APrim* primB, const ATransform* transformB)
{
    TestPrimIntersectFunc func = ms_aapfnTestPrimIntersect[primA->m_ePrimType][primB->m_ePrimType];
    if (func != 0)
    {
        return func(primA, transformA, primB, transformB, 0);
    }
    func = ms_aapfnTestPrimIntersect[primB->m_ePrimType][primA->m_ePrimType];
    if (func != 0)
    {
        return func(primB, transformB, primA, transformA, 0);
    }
    return false;
}

// Clears the function table, then lets every primitive class register its own functions.
void __stdcall APrim::InitialiseAllPrimStatics()
{
    if (!m_sClass.IsStaticInitialised())
    {
        // The inner loop tests and advances the outer loop's index, so only the first column is cleared.
        // That is what the original does (the table is zero at start-up anyway).
        for (int typeA = 0; typeA < NUM_PRIMTYPES; typeA++)
        {
            for (int typeB = 0; typeA < NUM_PRIMTYPES; typeA++)
            {
                ms_aapfnTestPrimIntersect[typeA][typeB] = 0;
            }
        }
        m_sClass.RecurseTree(0, 0, InitialiseStatic_Callback, 0);
    }
}

bool __stdcall APrim::Imp_FindPrimIntersect(const APrim* primA, const ATransform* transformA,
                                            const APrim* primB, const ATransform* transformB,
                                            APrimIntersectResult* result)
{
    TestPrimIntersectFunc func = ms_aapfnTestPrimIntersect[primA->m_ePrimType][primB->m_ePrimType];
    bool wasSwapped = false;
    if (result != 0)
    {
        wasSwapped = result->m_bSwapped;
    }
    bool hit;
    if (func != 0)
    {
        if (result != 0)
        {
            result->m_bSwapped = false;
        }
        hit = func(primA, transformA, primB, transformB, result);
    }
    else
    {
        func = ms_aapfnTestPrimIntersect[primB->m_ePrimType][primA->m_ePrimType];
        if (func != 0)
        {
            if (result != 0)
            {
                result->m_bSwapped = true;
            }
            hit = func(primB, transformB, primA, transformA, result);
        }
        else
        {
            hit = false;
        }
    }
    if (result != 0)
    {
        result->m_bSwapped = wasSwapped;
    }
    return hit;
}

bool __stdcall APrim::TestPrimIntersect_Sphere_Sphere(const APrim* primA, const ATransform* transformA,
                                                      const APrim* primB, const ATransform* transformB,
                                                      APrimIntersectResult* result)
{
    return Basic_Sphere_Sphere(transformA->GetTranslate(), static_cast<const APrimSphere*>(primA)->GetRadius(),
                               transformB->GetTranslate(), static_cast<const APrimSphere*>(primB)->GetRadius(),
                               result);
}

bool __stdcall APrim::InitialiseStatic_Callback(Toshi::TClass* primClass, void*)
{
    if (!primClass->IsStaticInitialised())
    {
        primClass->InitialiseStatic();
    }
    return true;
}
