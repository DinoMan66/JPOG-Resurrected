// AGameController: owns the park, its managers and the scene graph groups.
#include "AGameController.h"
#include "TTextureResource.h"
#include "ASaveData.h"
#include "TNewDelete.h"
#include "AUnitManager.h"
#include "AParkManager.h"
#include "ATarget.h"
#include "ATargetController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ACameraManager.h"
#include "ACheatActivator.h"
#include "TLightingNode.h"
#include "ATreeManager.h"
#include "ASimJPTerrain.h"
#include "AGUISystem.h"
#include "AMissionController.h"
#include "ATerrainSelection.h"
#include "TGUIScreen.h"
#include "TJPShadowFudgeNode.h"
#include "TKernelInterface.h"
#include "TRenderInterface.h"
#include "TVector.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGameController)

Toshi::TEmitter<AGameController, AGameController::FlushDinosaurModelsEvent>& AGameController::GetFlushDinosaurModelsEmitter()
{
    return m_oFlushDinosaurModelsEmitter;
}

Toshi::TMaterial* AGameController::GetInvalidRoadMat()
{
    return m_pInvalidRoadMat;
}

void AGameController::QueueMovie(MOVIE movie, float a, bool b, float c)
{
}

void AGameController::UpdateMipTweaks()
{
}

bool AGameController::PlayMovie(MOVIE movie, ARootState* returnState)
{
    return false;
}

Toshi::TTextureResource* AGameController::GetTexture(unsigned int index)
{
    return g_8c4880[index];
}

AParkManager* AGameController::GetParkManager()
{
    return m_pParkManager;
}

const AParkManager* AGameController::GetParkManagerConst() const
{
    return m_pParkManager;
}

float AGameController::GetWaterHeight()
{
    return m_fWaterHeight;
}

void AGameController::MovieFinished(MOVIE movie)
{
    MovieFinishedEvent event(movie);
    m_oMovieFinishedEmitter.Throw(event);
}

bool __stdcall AGameController::PlayMovieInGame(const char* name)
{
    return PlayMovieAux(static_cast<MOVIE>(11), name, 0, true);
}

bool __stdcall AGameController::PlayMovieExplicit(const char* name, ARootState* returnState)
{
    return PlayMovieAux(static_cast<MOVIE>(11), name, returnState, false);
}

Toshi::TMaterial* AGameController::GetMaterial(unsigned int index)
{
    if (static_cast<int>(index) >= 0)
        return m_apMaterials[index];
    return 0;
}

bool AGameController::sm_bInitializePark;

void AGameController::OnActivate()
{
    if (m_pTargetController != 0)
    {
        m_pTargetController->Activate(true);
    }
    m_pUnitManager->Activate(true);
    m_pParkManager->Activate(true);
    m_pTarget->Activate(true);
    TTask::OnActivate();
}

void AGameController::UseCameraManagerAsTarget(bool useCameraManager)
{
    ATargetController* controller = g_oApplication.GetRootTask()->GetCameraManager();
    if (!useCameraManager && m_pTargetController != 0)
    {
        controller = m_pTargetController;
    }
    m_pTarget->SetTargetController(*controller);
}

AParticleSystem* AGameController::GetParticleSystem() const
{
    return g_oApplication.GetRootTask()->GetParticleSystem();
}

void AGameController::OnDestroy()
{
    for (int i = 0; i < 11; i++)
    {
        if (m_apSceneGroups[i])
        {
            m_apSceneGroups[i]->DestroyResource();
        }
        if (m_apShadowingGroups[i])
        {
            reinterpret_cast<Toshi::TResource*>(m_apShadowingGroups[i])->DestroyResource();
        }
    }
    UnloadTextures();
    delete m_pCheatActivator;
    m_pCheatActivator = 0;
}

void AGameController::SetParkVisible(bool visible)
{
    m_bParkVisible = visible;
    if (visible == true)
    {
        for (int i = 0; i < 11; i++)
        {
            m_apSceneGroups[i]->SetFlags(m_apSceneGroups[i]->GetFlags() | 2);
        }
    }
    else
    {
        AParkManager::GetTreeManager()->ResetCacheRegion(0, 0, AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX() - 1, AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ() - 1, false);
        for (int i = 0; i < 11; i++)
        {
            m_apSceneGroups[i]->SetFlags(m_apSceneGroups[i]->GetFlags() & ~2);
        }
    }
}

void AGameController::SetAlphaUnitAmbient(float red, float green, float blue)
{
    Toshi::TVector4 colour(red + 0.1f, green, blue, 0.0f);
    Toshi::TMath::Clip(colour.x, 0.0f, 1.0f);
    m_apSceneGroups[7]->SetAmbientColour(colour);
}

void AGameController::UnloadTextures()
{
    int i;
    for (i = 0; i < 17; i++)
    {
        g_8c4880[i]->DestroyResource();
    }
    for (i = 0; i < 17; i++)
    {
        m_apMaterials[i]->DestroyResource();
        m_apMaterials[i] = 0;
    }
    m_pInvalidRoadMat->DestroyResource();
    m_pInvalidRoadMat = 0;
}

// The direction of the light and the colours of the groups that are lit normally
extern const Toshi::TMatrix44 g_8c48e0;
extern const Toshi::TMatrix44 g_8c4920;

// Makes a lighting node for every group of the scene and creates the managers of the game
bool AGameController::OnCreate()
{
    m_bParkVisible = false;
    g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->SetPointerVisible(false);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(1.0f, 0, -1);
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(1.0f, 0, -1);
    // The original has a timer here that it never reads
    Toshi::THPTimer timer;
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    Toshi::TResource* parent = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(0x11));
    for (int i = 0; i < 11; i++)
    {
        m_apSceneGroups[i] = static_cast<Toshi::TLightingNode*>(renderer->CreateResource(&Toshi::TLightingNode::m_sClass, 0, parent));
        m_apSceneGroups[i]->SetLightDirectionMatrix(g_8c48e0);
        m_apSceneGroups[i]->SetLightColourMatrix(g_8c4920);
        m_apSceneGroups[i]->SetFlags(m_apSceneGroups[i]->GetFlags() & ~2);
        m_apShadowingGroups[i] = static_cast<Toshi::TJPShadowFudgeNode*>(
            renderer->CreateResource(&Toshi::TJPShadowFudgeNode::m_sClass, 0, m_apSceneGroups[i]));
    }
    Toshi::TVector4 ambient(0.27f, 0.27f, 0.27f, 0.0f);
    m_apSceneGroups[0]->SetAmbientColour(ambient);
    m_apSceneGroups[1]->SetAmbientColour(ambient);
    m_apSceneGroups[2]->SetAmbientColour(ambient);
    m_apSceneGroups[3]->SetAmbientColour(ATerrainSelection::sm_vValidCol.x * 0.71f, ATerrainSelection::sm_vValidCol.y * 0.71f,
                                         ATerrainSelection::sm_vValidCol.z * 0.71f);
    m_apSceneGroups[4]->SetAmbientColour(ATerrainSelection::sm_vInvalidCol.x * 0.71f, ATerrainSelection::sm_vInvalidCol.y * 0.71f,
                                         ATerrainSelection::sm_vInvalidCol.z * 0.71f);
    m_apSceneGroups[5]->SetAmbientColour(0.14f, 0.39f, 0.13f);
    m_apSceneGroups[6]->SetAmbientColour(0.8f, 0.3f, 0.3f);
    m_apSceneGroups[8]->SetAmbientColour(0.3f, 0.3f, 0.9f);
    m_apSceneGroups[9]->SetAmbientColour(0.27f, 0.27f, 0.27f);
    m_apSceneGroups[9]->SetLightDirectionMatrix(g_8c48e0);
    m_apSceneGroups[9]->SetLightColourMatrix(g_8c4920);
    m_apSceneGroups[10]->SetAmbientColour(0.8f, 0.8f, 0.8f);
    SetAlphaUnitAmbient(0.27f, 0.27f, 0.27f);
    // Only the first light has a colour
    m_apSceneGroups[3]->SetLightColourMatrix(Toshi::TMatrix44(
        ATerrainSelection::sm_vValidCol.x, ATerrainSelection::sm_vValidCol.y, ATerrainSelection::sm_vValidCol.z, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    m_apSceneGroups[4]->SetLightColourMatrix(Toshi::TMatrix44(
        ATerrainSelection::sm_vInvalidCol.x, ATerrainSelection::sm_vInvalidCol.y, ATerrainSelection::sm_vInvalidCol.z, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    m_apSceneGroups[5]->SetLightColourMatrix(Toshi::TMatrix44(
        0.24f, 0.59f, 0.21f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    m_apSceneGroups[6]->SetLightColourMatrix(Toshi::TMatrix44(
        0.9f, 0.4f, 0.4f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    m_apSceneGroups[8]->SetLightColourMatrix(Toshi::TMatrix44(
        0.3f, 0.3f, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    LoadTextures();
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(1.0f, 0, -1);
    m_pUnitManager->Create();
    AGUISystem::GetGUISystem()->GetMenu()->ResolveUnits();
    if (m_pTargetController)
    {
        m_pTargetController->Create();
    }
    g_oTheApp.GetRootTask()->IncrementLoadingProgress(1.0f, 0, -1);
    m_pParkManager->Create();
    m_pTarget->Create();
    if (m_pTargetController)
    {
        m_pTarget->SetTargetController(*m_pTargetController);
    }
    else
    {
        m_pTarget->SetTargetController(*g_oTheApp.GetRootTask()->GetCameraManager());
    }
    g_oTheApp.GetRootTask()->GetMissionController()->StartCurrentMission(false);
    Toshi::TGUIScreen* screen = g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen();
    screen->SetPointerPosition(screen->GetWidth() / 2, screen->GetHeight() / 2);
    screen->SetPointerVisible(true);
    return TTask::OnCreate();
}
