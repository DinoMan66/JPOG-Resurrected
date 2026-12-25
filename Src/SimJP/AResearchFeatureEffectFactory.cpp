// AResearchFeatureEffect (SimJP.exe): creation through the class registry.
#include "AResearchEffects.h"
#include "TNewDelete.h"

TObject* __stdcall AResearchFeatureEffect::CreateObjectInPlace(void* p)
{
    return new (p) AResearchFeatureEffect;
}

TObject* __stdcall AResearchFeatureEffect::CreateObject()
{
    return new AResearchFeatureEffect;
}

AResearchEffect* __stdcall AResearchFeatureEffect::Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager)
{
    return new AResearchFeatureEffect;
}
