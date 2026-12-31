// AGameController: saving the game.
#include "AGameController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "ACheatActivator.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "ASimJPTerrain.h"
#include "AWallManager.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

bool AGameController::Serialise(ASaveData& data)
{
    m_pUnitManager->SerialiseUID(data);
    data.f472d90(GetParkManager());
    data.f472d00(g_oTheApp.GetRootTask()->GetCameraManager());
    data.f472c70(m_pUnitManager);
    return true;
}

bool AGameController::Deserialise(ASaveData& data)
{
    if (m_pCheatActivator)
    {
        m_pCheatActivator->ResetActiveCheats();
    }
    // The old park goes first, with the models of its dinosaurs
    AParkManager::GetWallManager()->DestroyAllUnits();
    m_pUnitManager->DestroyAllUnits();
    FlushDinosaurModelsEvent event;
    m_oFlushDinosaurModelsEmitter.Throw(&event);
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    AParkManager::GetDNAManager()->GetDinoList()->UnloadAllModels();
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    Toshi::TRenderInterface::GetRenderer()->FlushDyingResources();
    g_oTheApp.GetRootTask()->UnloadDinosaurLibraries();
    m_pUnitManager->DeserialiseUID(data);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(1.0f, 0, -1);
    data.f472be0(GetParkManager());
    data.f472b50(g_oTheApp.GetRootTask()->GetCameraManager());
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(1.0f, 0, -1);
    data.f472ac0(m_pUnitManager);
    GetParkManager()->GetRoadNetwork()->PostDeserialise();
    GetParkManager()->GetTerrain()->Precache();
    return true;
}
