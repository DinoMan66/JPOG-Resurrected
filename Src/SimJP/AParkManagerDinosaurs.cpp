// AParkManager: the dinosaurs of a new park.
#include "AParkManager.h"
#include "AApplication.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "TSystem.h"
#include "TVector.h"

extern AApplication g_oTheApp;

void AParkManager::CreateInitialDinosaurs()
{
    g_oTheApp.GetRootTask()->GetGameController()->GetParkManager();
    ASimJPTerrain* terrain = GetTerrain();
    g_oTheApp.GetRootTask()->GetGameController()->GetParkManager();
    ADinoList* dinosaurs = GetDNAManager()->GetDinoList();
    Toshi::TVector3 position;
    position.x = 315.0f;
    position.y = 0.0f;
    position.z = 679.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    int species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Spino"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 297.0f;
    position.y = 0.0f;
    position.z = 661.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 242.0f;
    position.y = 0.0f;
    position.z = 135.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 267.0f;
    position.y = 0.0f;
    position.z = 157.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 332.0f;
    position.y = 0.0f;
    position.z = 158.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 287.0f;
    position.y = 0.0f;
    position.z = 161.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 373.0f;
    position.y = 0.0f;
    position.z = 126.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 190.0f;
    position.y = 0.0f;
    position.z = 686.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 184.0f;
    position.y = 0.0f;
    position.z = 644.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 237.0f;
    position.y = 0.0f;
    position.z = 606.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 404.0f;
    position.y = 0.0f;
    position.z = 130.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 395.0f;
    position.y = 0.0f;
    position.z = 87.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 343.0f;
    position.y = 0.0f;
    position.z = 80.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 272.0f;
    position.y = 0.0f;
    position.z = 109.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 194.0f;
    position.y = 0.0f;
    position.z = 661.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
    position.x = 166.0f;
    position.y = 0.0f;
    position.z = 758.0f;
    position.y = -terrain->GetHeightField()->GetHeight(position.x, position.z);
    species = dinosaurs->FindDinosaur(Toshi::TSystem::GetCStringPool()->Get("Galli"));
    dinosaurs->SpawnNewDinosaur(species, position, Toshi::TVector3::VEC_POSX);
}
