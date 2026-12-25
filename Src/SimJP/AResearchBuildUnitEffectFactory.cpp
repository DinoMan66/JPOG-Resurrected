// AResearchBuildUnitEffect (SimJP.exe): creation through the class registry.
#include "AResearchEffects.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "AFeatureInfo.h"
#include "TSystem.h"
#include "AUnitFactoryUnitType.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TObject* __stdcall AResearchBuildUnitEffect::CreateObjectInPlace(void* p)
{
    return new (p) AResearchBuildUnitEffect;
}

TObject* __stdcall AResearchBuildUnitEffect::CreateObject()
{
    return new AResearchBuildUnitEffect;
}

void AResearchBuildUnitEffect::OnRetract(AResearchItem* item, bool refund)
{
    AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
    features->SetFeatureAvailable(Toshi::TSystem::GetCStringPool()->Get(m_pUnitType->GetName()), false);
}

AResearchEffect* __stdcall AResearchBuildUnitEffect::Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager)
{
    AResearchBuildUnitEffect* effect = new AResearchBuildUnitEffect;
    AUnitFactory* factory = AUnitManager::GetUnitManager()->GetUnitFactory();
    if (value->GetType() == PPropertyValue::TYPE_TPCSTRING)
    {
        AUnitFactoryUnitType* unitType = factory->GetUnitType(value->GetTPCString());
        if (!unitType)
        {
            return 0;
        }
        effect->m_pUnitType = unitType;
    }
    return effect;
}
