// AResearchBuildUnitEffect (SimJP.exe): creation through the class registry.
#include "ARegisteredClasses.h"
#include "TNewDelete.h"

TObject* __stdcall AResearchBuildUnitEffect::CreateObjectInPlace(void* p)
{
    return new (p) AResearchBuildUnitEffect;
}

TObject* __stdcall AResearchBuildUnitEffect::CreateObject()
{
    return new AResearchBuildUnitEffect;
}
