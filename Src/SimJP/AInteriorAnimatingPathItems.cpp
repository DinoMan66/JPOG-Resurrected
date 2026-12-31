// AInteriorAnimatingPath: finding and choosing animations.
#include "AInteriorAnimatingPath.h"
#include "AInteriorAnimatingPathData.h"
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AUnitBuilding.h"
#include "AUnitComponent.h"

extern AApplication g_oTheApp;

bool AInteriorAnimatingPath::StopAnimPlaying(AUnit& unit, AAnimationItemRef* reference)
{
    AInteriorAnimatingPathData* data = static_cast<AInteriorAnimatingPathData*>(m_pData);
    if (!reference)
    {
        reference = FindAnimationItemRef(unit);
    }
    if (reference)
    {
        int state = 0;
        if (data->m_iComponentIndex != -1)
        {
            state = static_cast<AUnitBuilding*>(m_oBuilding->m_pUnit)->GetMasterBuilding()->GetComponent(data->m_iComponentIndex)->GetUserAestheticState(unit, data->m_iPathCode);
        }
        AInteriorAnimatingPathData::AAnimationItem* item = reference->m_pItem;
        AAnimatableObject* object = static_cast<AActiveUnit&>(unit).GetAnimatableObject();
        if (!item->m_aoEndAnims[state]->IsEmpty())
        {
            object->StopAnimStateLinked(item->m_eAnimState, *item->m_aoEndAnims[state], false);
        }
        else
        {
            object->StopAnimState(item->m_eAnimState);
        }
    }
    return reference != 0;
}

AInteriorAnimatingPathData::AAnimationItem* AInteriorAnimatingPath::ChooseAnimationItem(Toshi::TQList<AInteriorAnimatingPathData::AAnimationItem>& items, AUnitComponent::AUserAestheticState state)
{
    int total = 0;
    Toshi::TQList<AInteriorAnimatingPathData::AAnimationItem>::Iterator it;
    for (it = items.Begin(); it != Toshi::TQList<AInteriorAnimatingPathData::AAnimationItem>::Iterator(items.End()); ++it)
    {
        if (it->m_ucStates & (1 << state))
        {
            total += it->m_ucProbability;
        }
    }
    if (total == 0)
    {
        return 0;
    }
    int random = g_oTheApp.GetRootTask()->GetRandom().GetInt(1, total + 1);
    int count = 0;
    for (it = items.Begin(); it != Toshi::TQList<AInteriorAnimatingPathData::AAnimationItem>::Iterator(items.End()); ++it)
    {
        if (it->m_ucStates & (1 << state))
        {
            count += it->m_ucProbability;
            if (count >= random)
            {
                return it;
            }
        }
    }
    return 0;
}
