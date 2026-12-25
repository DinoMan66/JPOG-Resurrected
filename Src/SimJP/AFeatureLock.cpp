// AFeatureLock: forbids the management features while a state owns the screen.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFeatureLock.h"
#include "AFeatureInfo.h"
#include "TSystem.h"
#include "TPString.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AFeatureLock::f53a960()
{
    AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
    Toshi::TPCString path = Toshi::TSystem::GetCStringPool()->Get("Path");
    Toshi::TPCString build = Toshi::TSystem::GetCStringPool()->Get("Build");
    Toshi::TPCString research = Toshi::TSystem::GetCStringPool()->Get("AResearchDialog");
    Toshi::TPCString fossilHunt = Toshi::TSystem::GetCStringPool()->Get("AFossilHuntDialog");
    Toshi::TPCString fossilMarket = Toshi::TSystem::GetCStringPool()->Get("AFossilMarketDialog");
    Toshi::TPCString inventory = Toshi::TSystem::GetCStringPool()->Get("ADNAInventoryDialog");
    Toshi::TPCString mail = Toshi::TSystem::GetCStringPool()->Get("Mail");
    features->SetFeatureAllowed(path, m_bPathAllowed);
    features->SetFeatureAllowed(build, m_bBuildAllowed);
    features->SetFeatureAllowed(research, m_bResearchAllowed);
    features->SetFeatureAllowed(fossilHunt, m_bFossilHuntAllowed);
    features->SetFeatureAllowed(fossilMarket, m_bFossilMarketAllowed);
    features->SetFeatureAllowed(inventory, m_bDNAInventoryAllowed);
    features->SetFeatureAllowed(mail, m_bMailAllowed);
    m_bLocked = false;
}

void AFeatureLock::f53aae0()
{
    AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
    Toshi::TPCString path = Toshi::TSystem::GetCStringPool()->Get("Path");
    Toshi::TPCString build = Toshi::TSystem::GetCStringPool()->Get("Build");
    Toshi::TPCString research = Toshi::TSystem::GetCStringPool()->Get("AResearchDialog");
    Toshi::TPCString fossilHunt = Toshi::TSystem::GetCStringPool()->Get("AFossilHuntDialog");
    Toshi::TPCString fossilMarket = Toshi::TSystem::GetCStringPool()->Get("AFossilMarketDialog");
    Toshi::TPCString inventory = Toshi::TSystem::GetCStringPool()->Get("ADNAInventoryDialog");
    Toshi::TPCString mail = Toshi::TSystem::GetCStringPool()->Get("Mail");
    m_bPathAllowed = features->IsFeatureAllowed(path);
    m_bBuildAllowed = features->IsFeatureAllowed(build);
    m_bResearchAllowed = features->IsFeatureAllowed(research);
    m_bFossilHuntAllowed = features->IsFeatureAllowed(fossilHunt);
    m_bFossilMarketAllowed = features->IsFeatureAllowed(fossilMarket);
    m_bDNAInventoryAllowed = features->IsFeatureAllowed(inventory);
    m_bMailAllowed = features->IsFeatureAllowed(mail);
    features->SetFeatureAllowed(path, false);
    features->SetFeatureAllowed(build, false);
    features->SetFeatureAllowed(research, false);
    features->SetFeatureAllowed(fossilHunt, false);
    features->SetFeatureAllowed(fossilMarket, false);
    features->SetFeatureAllowed(inventory, false);
    features->SetFeatureAllowed(mail, false);
    m_bLocked = true;
}

AFeatureLock::~AFeatureLock()
{
}
