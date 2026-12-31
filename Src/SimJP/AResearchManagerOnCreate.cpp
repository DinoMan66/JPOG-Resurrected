// AResearchManager: what it knows about at the start, and the events it listens to.
#include "AResearchManager.h"
#include "AApplication.h"
#include "AFeatureInfo.h"
#include "AResearchDiseaseFoundRequirement.h"
#include "AResearchEffects.h"
#include "AResearchItem.h"
#include "AResearchListRequirements.h"
#include "AResearchParkHasOpenedRequirement.h"
#include "AResearchParkRatingRequirement.h"
#include "AResearchSerumFoundEffect.h"
#include "AResearchUpgradeUnitEffect.h"
#include "AResearchVaccineFoundEffect.h"
#include "ARootTask.h"
#include "AUnitManager.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

bool AResearchManager::OnCreate()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    RegisterRequirement(pool->Get("Research"), AResearchItemRequirement::Create);
    RegisterRequirement(pool->Get("UnitInPark"), AResearchUnitInParkRequirement::Create);
    RegisterRequirement(pool->Get("ParkRating"), AResearchParkRatingRequirement::Create);
    RegisterRequirement(pool->Get("ParkHasOpened"), AResearchParkHasOpenedRequirement::Create);
    RegisterRequirement(pool->Get("DiseaseFound"), AResearchDiseaseFoundRequirement::Create);
    RegisterEffect(pool->Get("BuildUnit"), AResearchBuildUnitEffect::Create);
    RegisterEffect(pool->Get("UpgradeUnit"), AResearchUpgradeUnitEffect::Create);
    RegisterEffect(pool->Get("Feature"), AResearchFeatureEffect::Create);
    RegisterEffect(pool->Get("VaccineFound"), AResearchVaccineFoundEffect::Create);
    RegisterEffect(pool->Get("SerumFound"), AResearchSerumFoundEffect::Create);
    m_oUnitCreationListener.Connect(&AUnitManager::GetUnitManager()->m_oUnitCreationEmitter, this, OnUnitCreation, 0);
    m_oFeatureChangeListener.Connect(g_oTheApp.GetRootTask()->GetFeatureInfo()->GetFeatureChangeEmitter(), this, OnFeatureChange, 0);
    Load("Data/Research.ini");
    // every item not yet available starts retracted
    for (Toshi::TNodeList<AResearchItem>::Iterator it = m_oNotAvailableItems.Begin(); it != m_oNotAvailableItems.End(); ++it)
    {
        it->OnRetract(false);
    }
    UpdateItems();
    return true;
}
