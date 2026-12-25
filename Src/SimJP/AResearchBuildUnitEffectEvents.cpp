// AResearchBuildUnitEffect: reports a kind of unit that can be built now.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AResearchEffects.h"
#include "AResearchItem.h"
#include "AParkManager.h"
#include "AParkEventSystem.h"
#include "AApplication.h"
#include "AFeatureInfo.h"
#include "ARootTask.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"
#include "PPropertyValue.h"

extern AApplication g_oTheApp;

void AResearchBuildUnitEffect::OnAvailable(AResearchItem* item, bool immediate)
{
    if (immediate)
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x6E, item->GetScreenName(), false, 0, 0.0f);
    }
}

void AResearchBuildUnitEffect::OnReceive(AResearchItem* item, bool immediate)
{
    if (immediate)
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x70, m_pUnitType->GetScreenName(), false, 0, 0.0f);
    }
    AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
    features->SetFeatureAvailable(Toshi::TSystem::GetCStringPool()->Get(m_pUnitType->GetName()), true);
}
