// APrim: the intersection tests that a plugin does itself.
#include "APrim.h"
#include "APrimPlugins.h"

bool APrim::TestPrimIntersect_Plugin_Prim(const APrim* primA, const ATransform* transformA, const APrim* primB, const ATransform* transformB,
                                          APrimIntersectResult* result)
{
    const APrimPlugin* plugin = static_cast<const APrimPlugin*>(primA);
    plugin->IsPrimIntersectSupported(primB);
    return plugin->FindIntersect(transformA, primB, transformB, result);
}

float APrim::FindPrimRayIntersect_Plugin(const APrim* prim, const ATransform* transform, const Toshi::TVector3& start, const Toshi::TVector3& direction,
                                         RayIntersectList& hits, float maxDistance, int maxHits)
{
    return static_cast<const APrimPlugin*>(prim)->FindRayIntersect(transform, start, direction, hits, maxDistance, maxHits);
}