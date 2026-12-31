// AGUISystem: the menu follows the features that are allowed. In a file of its own: the original calls GetMenu out of line.
#include "AFeatureInfo.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"

bool AGUISystem::OnFeatureChange(AGUISystem* system, AFeatureInfo* featureInfo, AFeatureInfo::FeatureChangeEvent* event)
{
    AGUIMenuItem* rootItem = static_cast<AGUIMenuItem*>(system->GetMenu()->GetRootItem());
    if (rootItem)
    {
        AGUIMenuItem* item = rootItem->FindChildItem(event->m_oName, true);
        if (item)
        {
            if (event->m_uiFlags & 3)
            {
                item->RemoveState(1);
            }
            else
            {
                item->AddState(1);
            }
            system->m_pMenu->PropagateState(1, rootItem);
            if (system->GetMenu()->IsInvoked())
            {
                system->GetMenu()->UpdateMenu(0);
            }
        }
    }
    return true;
}
