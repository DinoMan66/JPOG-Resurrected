// AResearchFeatureEffect: makes a feature of the game available.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ARegisteredClasses.h"
#include "AResearchItem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParkManager.h"
#include "AParkEventSystem.h"
#include "PPropertyValue.h"

void AResearchFeatureEffect::OnAvailable(AResearchItem* item, bool immediate)
{
    if (immediate)
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x6E, item->GetScreenName(), false, 0, 0.0f);
    }
}

void AResearchFeatureEffect::OnReceive(AResearchItem* item, bool immediate)
{
    g_oApplication.GetRootTask()->GetFeatureInfo()->SetFeatureAvailable(item->GetName(), true);
}

void AResearchFeatureEffect::OnRetract(AResearchItem* item, bool immediate)
{
    g_oApplication.GetRootTask()->GetFeatureInfo()->SetFeatureAvailable(item->GetName(), false);
}
