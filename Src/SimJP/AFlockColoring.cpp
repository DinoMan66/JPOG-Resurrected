// AFlock: the scene group of the herd's first unit.
#include "AFlock.h"
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AInstanceNode.h"
#include "ARootTask.h"
#include "AUnit.h"
#include "TGFXFileInstanceObject.h"
#include "TJPShadowFudgeNode.h"
#include "TTransformObject.h"

extern AApplication g_oTheApp;

// The first unit once looked different; both cases now use the same group
bool AFlock::SetAlphaColoring(AFlockUnit* flockUnit, bool alpha)
{
    if (flockUnit->GetProxy() != 0 && flockUnit->GetProxy()->m_pUnit != 0)
    {
        AVisibleUnit* unit = static_cast<AVisibleUnit*>(flockUnit->GetProxy()->m_pUnit);
        Toshi::TGFXFileInstanceObject* instance = unit->GetAnimatableObject()->GetModelInstance()->m_pInstanceNode->GetInstance();
        if (instance)
        {
            if (alpha == true)
            {
                instance->GetTransformObject()->SetParent(g_oTheApp.GetRootTask()->GetGameController()->GetShadowingSceneGraphGroup(7));
            }
            else
            {
                instance->GetTransformObject()->SetParent(g_oTheApp.GetRootTask()->GetGameController()->GetShadowingSceneGraphGroup(7));
            }
        }
        return true;
    }
    return false;
}
