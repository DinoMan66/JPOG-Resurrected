// AWallUnitNode: the units that stand for the three kinds of wall post when their properties are looked up.
#include "AWallUnitNode.h"
#include "AUnitManager.h"
#include "AUnit.h"

extern Toshi::TCString g_8b2a28;     // the unit types of the wall posts
extern Toshi::TCString g_8b2a48;
extern Toshi::TCString g_8b2a68;

void AWallUnitNode::CreateStatics()
{
    sm_pPT1Unit = AUnitManager::GetUnitManager()->CreateStandAloneUnit(g_8b2a28);
    sm_pPT2Unit = AUnitManager::GetUnitManager()->CreateStandAloneUnit(g_8b2a48);
    sm_pPT3Unit = AUnitManager::GetUnitManager()->CreateStandAloneUnit(g_8b2a68);
    sm_pPT1Unit->SetVar(11, 0.0f);
    sm_pPT2Unit->SetVar(11, 0.0f);
    sm_pPT3Unit->SetVar(11, 0.0f);
}