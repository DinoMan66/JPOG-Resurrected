// AGameController: the water height of the park.
#include "AGameController.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"

void AGameController::SetWaterHeight(float height)
{
    m_fWaterHeight = 0.0f;
    GetParkManager();
    AParkManager::GetTerrain()->SetWaterHeight(0.0f);
}
