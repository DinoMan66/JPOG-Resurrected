// AParkManager: the roads of a new park, and taking the park away.
#include "AParkManager.h"
#include "AApplication.h"
#include "AFloatHudElement.h"
#include "AGUISystem.h"
#include "AGameController.h"
#include "AMinimap.h"
#include "AParticleSystem.h"
#include "AParticles.h"
#include "APopupHudClasses.h"
#include "ARoadNetwork.h"
#include "ARootTask.h"
#include "AWallManager.h"
#include "TNewDelete.h"
#include "TKernelInterface.h"
#include "ASimJPHeightField.h"
#include "ASimJPTerrain.h"

extern AApplication g_oTheApp;

void AParkManager::OnDestroy()
{
    AGUISystem* gui = AGUISystem::GetGUISystem();
    gui->RemoveHudElement(m_pMiniMap);
    gui->RemoveHudElement(m_unk48);
    gui->RemoveHudElement(m_unk4C);
    gui->RemoveHudElement(m_unk50);
    gui->RemoveHudElement(m_unk54);
    gui->RemoveHudElement(m_unk58);
    gui->RemoveHudElement(m_unk5C);
    gui->RemoveHudElement(m_unk60);
    gui->RemoveHudElement(m_unk64);
    gui->RemoveHudElement(m_unk68);
    gui->RemoveHudElement(m_unk6C);
    gui->RemoveHudElement(m_pFloatHudElement);
    gui->RemoveHudElement(m_pFenceBreakPopup);
    gui->RemoveHudElement(m_pDinoRampagePopup);
    gui->RemoveHudElement(m_pTornadoPopup);
    GetWallManager()->Destroy();
    g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->StopParticles(m_pGroupLensFlares);
    m_pGroupLensFlares = 0;
    delete m_pMiniMap;
    delete m_unk48;
    delete m_unk4C;
    delete m_unk50;
    delete m_unk54;
    delete m_unk58;
    delete m_unk5C;
    delete m_unk60;
    delete m_unk64;
    delete m_unk68;
    delete m_unk6C;
    delete m_pFloatHudElement;
    delete m_pFenceBreakPopup;
    delete m_pDinoRampagePopup;
    delete m_pTornadoPopup;
}

void AParkManager::CreateInitialRoads()
{
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(300.0f, 450.0f), Toshi::TVector2(400.0f, 450.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(400.0f, 450.0f), Toshi::TVector2(400.0f, 550.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(400.0f, 550.0f), Toshi::TVector2(300.0f, 550.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(300.0f, 550.0f), Toshi::TVector2(300.0f, 450.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(325.0f, 550.0f), Toshi::TVector2(325.0f, 450.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(350.0f, 550.0f), Toshi::TVector2(350.0f, 450.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(375.0f, 550.0f), Toshi::TVector2(375.0f, 450.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(300.0f, 475.0f), Toshi::TVector2(400.0f, 475.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(300.0f, 500.0f), Toshi::TVector2(400.0f, 500.0f));
    GetRoadNetwork()->CreateRoad(Toshi::TVector2(100.0f, 525.0f), Toshi::TVector2(200.0f, 525.0f));
}

void AParkManager::GenerateTerrain()
{
    g_oTheApp.GetKernel()->GetSystemTimer()->Update();
    g_oTheApp.GetKernel()->GetSystemTimer()->GetCurrent();
    switch (s_eIslandCreationType)
    {
    case 0:
        m_pSimJPTerrain->GenerateCustom(ASimJPHeightField::sm_uiDefaultSeed, ASimJPHeightField::sm_fDefaultBeachHeight,
                                        ASimJPHeightField::sm_fDefaultFalloff, ASimJPHeightField::sm_fDefaultIslandShapePower,
                                        ASimJPHeightField::sm_fDefaultHillHeight, ASimJPHeightField::sm_iDefaultNoOfMountains,
                                        ASimJPHeightField::sm_iDefaultMaxMountainRadius, ASimJPHeightField::sm_iDefaultMaxMountainHeight,
                                        ASimJPHeightField::sm_iDefaultNoOfRivers, ASimJPHeightField::sm_iDefaultNoOfRiverJoins,
                                        ASimJPHeightField::sm_fDefaultMinPercentBuildableLand,
                                        ASimJPHeightField::sm_fDefaultMaxPercentBuildableLand, ASimJPHeightField::sm_fDefaultWaterHeight);
        break;
    case 1:
    case 2:
    case 3:
        m_pSimJPTerrain->GenerateIslaNublar();
        break;
    }
    g_oTheApp.GetKernel()->GetSystemTimer()->Update();
    g_oTheApp.GetKernel()->GetSystemTimer()->GetCurrent();
}
