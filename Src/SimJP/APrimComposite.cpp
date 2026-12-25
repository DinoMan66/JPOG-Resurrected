// APrimComposite: a primitive made of other primitives.
#include "APrimComposite.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APrimComposite)

int APrimComposite::GetChildCount() const
{
    return m_aoChildren.Count();
}

const APrimComposite::Child& APrimComposite::GetChild(int index) const
{
    return m_aoChildren[index];
}

bool APrim::TestPrimIntersect_Composite_Prim(const APrim* primA, const ATransform* transformA, const APrim* primB, const ATransform* transformB,
                                             APrimIntersectResult* result)
{
    const APrimComposite* composite = static_cast<const APrimComposite*>(primA);
    bool hit = false;
    int numChildren = composite->GetChildCount();
    for (int i = 0; i < numChildren; i++)
    {
        const APrimComposite::Child& child = composite->GetChild(i);
        ATransform world;
        world.f64cc00(*transformA);
        world.f64f4c0(child.m_oTransform);
        hit |= TestPrimIntersect(child.m_pPrim, &world, primB, transformB);
        if (!result && hit)
        {
            break;
        }
    }
    return hit;
}
