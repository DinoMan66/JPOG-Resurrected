// AUnitManager: loads the model of a unit ahead of time.
#include "AUnitManager.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// A unit is made and thrown away again, so that everything it needs is there
void AUnitManager::PreloadUnit(const char* name)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AUnitFactoryUnitType* unitType = GetUnitManager()->GetUnitFactory()->GetUnitType(pool->Get(name));
    AAnimationSystem* animationSystem = g_oTheApp.GetRootTask()->GetAnimationSystem();
    Toshi::TPCString model;
    unitType->GetUnitAttribute(model, "Model", "Animations");
    if (!model.IsEmpty())
    {
        char szPath[] = "Data/Models/";
        Toshi::TCString fileName;
        fileName.Format("%s%s", szPath, model->GetString(0));
        animationSystem->LoadModel(fileName);
        AUnit* unit = GetUnitManager()->GetUnitFactory()->CreateUnit(*unitType);
        GetUnitManager()->GetUnitFactory()->DestroyUnit(unit);
        delete unit;
    }
}
