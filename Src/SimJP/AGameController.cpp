// AGameController: owns the park, its managers and the scene graph groups.
#include "AGameController.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AGameController)

ACheatActivator* AGameController::GetCheatActivator()
{
    return m_pCheatActivator;
}

Toshi::TEmitter<AGameController, AGameController::FlushDinosaurModelsEvent>& AGameController::GetFlushDinosaurModelsEmitter()
{
    return m_oFlushDinosaurModelsEmitter;
}

Toshi::TEmitter<AGameController, AGameController::MovieFinishedEvent>& AGameController::GetMovieFinishedEmitter()
{
    return m_oMovieFinishedEmitter;
}

bool AGameController::IsInitialisePark()
{
    return g_83d564;
}

Toshi::TJPShadowFudgeNode* AGameController::GetShadowingSceneGraphGroup(unsigned int group)
{
    return m_apShadowingGroups[group];
}

Toshi::TLightingNode* AGameController::GetSceneGraphGroup(unsigned int group)
{
    return m_apSceneGroups[group];
}

Toshi::TMaterial* AGameController::GetInvalidRoadMat()
{
    return m_pInvalidRoadMat;
}

bool AGameController::IsParkVisible() const
{
    return m_bParkVisible;
}

bool AGameController::AreGameSystemsDisabled(unsigned int systems) const
{
    if ((m_uiDisabledSystems & systems) != 0)
    {
        return true;
    }
    return false;
}

void AGameController::DisableGameSystems(unsigned int systems)
{
    m_uiDisabledSystems |= systems;
}

void AGameController::EnableGameSystems(unsigned int systems)
{
    m_uiDisabledSystems &= ~systems;
}

ATarget* AGameController::GetTarget()
{
    return m_pTarget;
}

AUnitManager* AGameController::GetUnitManager()
{
    return m_pUnitManager;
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

bool AGameController::ms_bInitialisePark;

void __stdcall AGameController::SetInitialisePark(bool initialise)
{
    ms_bInitialisePark = initialise;
}
