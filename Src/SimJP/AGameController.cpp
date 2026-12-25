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

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGameController)

Toshi::TEmitter<AGameController, AGameController::FlushDinosaurModelsEvent>& AGameController::GetFlushDinosaurModelsEmitter()
{
    return m_oFlushDinosaurModelsEmitter;
}

Toshi::TEmitter<AGameController, AGameController::MovieFinishedEvent>& AGameController::GetMovieFinishedEmitter()
{
    return m_oMovieFinishedEmitter;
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
    Toshi::TVector4 colour(0.1f + red, green, blue, 0.0f);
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
