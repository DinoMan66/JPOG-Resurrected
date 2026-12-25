// AUnitIcons: finding and removing the icon of a unit; called out of line by AUnitIconsNodes.cpp.
#include "AUnitManager.h"
#include "AUnitIcons.h"
#include "AUnit.h"
#include "TNewDelete.h"

void __stdcall AUnitIcons::DestroyIcons()
{
    sm_oGUIPaintListener.Disconnect();
}

void AUnitIcons::RemoveIcon(unsigned int uid)
{
    for (Toshi::TNodeList<AUnitIconNode>::Iterator it = sm_oUnitIcons.Begin(); it != sm_oUnitIcons.End();)
    {
        AUnitIconNode* node = it.Get();
        ++it;
        if (node->m_oUnit.Get() == 0)
        {
            delete sm_oUnitIcons.Remove(node);
        }
        else if (node->m_oUnit->GetUnit() && node->m_oUnit->GetUnit()->GetUID() == uid)
        {
            node->m_oUnit = 0;
            delete sm_oUnitIcons.Remove(node);
        }
    }
    for (Toshi::TNodeList<AUnitIconNode>::Iterator animIt = sm_oUnitIconsAnimating.Begin(); animIt != sm_oUnitIconsAnimating.End();)
    {
        AUnitIconNode* node = animIt.Get();
        ++animIt;
        if (node->m_oUnit->GetUnit() && node->m_oUnit->GetUnit()->GetUID() == uid)
        {
            node->m_oUnit = 0;
            delete sm_oUnitIconsAnimating.Remove(node);
        }
    }
}

// Icons without a unit are removed on the way.
AUnitIconNode* AUnitIcons::FindIcon(unsigned int uid)
{
    for (Toshi::TNodeList<AUnitIconNode>::Iterator it = sm_oUnitIcons.Begin(); it != sm_oUnitIcons.End();)
    {
        AUnitIconNode* node = it.Get();
        ++it;
        if (node->m_oUnit.Get() == 0)
        {
            delete sm_oUnitIcons.Remove(node);
        }
        else if (node->m_oUnit->GetUnit() && node->m_oUnit->GetUnit()->GetUID() == uid)
        {
            return node;
        }
    }
    for (Toshi::TNodeList<AUnitIconNode>::Iterator animIt = sm_oUnitIconsAnimating.Begin(); animIt != sm_oUnitIconsAnimating.End();)
    {
        AUnitIconNode* node = animIt.Get();
        ++animIt;
        if (node->m_oUnit->GetUnit() && node->m_oUnit->GetUnit()->GetUID() == uid)
        {
            return node;
        }
    }
    return 0;
}
