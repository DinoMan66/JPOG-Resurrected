// AAuxAestheticComponent: the items.
#include "AComponentClasses.h"
#include "AApplication.h"
#include "ARootTask.h"

void AAuxAestheticComponent::PlayRandomItem()
{
    PlayItem(&m_aItems[g_oApplication.GetRootTask()->GetRandom().GetInt(0, m_aItems.Count())]);
}
