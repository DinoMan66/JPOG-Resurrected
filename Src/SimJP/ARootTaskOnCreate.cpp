// ARootTask: what is created when the game starts.
#include "ARootTask.h"
#include "ABINKMoviePlayer.h"
#include "AFrontEndSplashState.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "AParticleSystem.h"
#include "APrim.h"
#include "ARootStateController.h"
#include "ATacMapState.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"

bool ARootTask::OnCreate()
{
    APrim::InitialiseAllPrimStatics();
    AOptionLogic optionLogic;
    optionLogic.EnumerateModes();
    m_pOptions->LoadOptions();
    DeserialiseOptions();
    SerialiseOptions();
    InitialiseConstants();
    if (!CreateRenderInterface())
    {
        return false;
    }
    CreateARenderer();
    CreateAnimationSystem();
    CreateInputSystem();
    CreateGUISystem();
    CreateGameStateController();
    CreateMissionController();
    CreateSoundSystem();
    CreateCameraManager();
    LoadMaterialLibrary(7);
    LoadMaterialLibrary(11);
    LoadMaterialLibrary(8);
    m_pParticleSystem->Create();
    ATacMapState::CreateTextures();
    Toshi::TRenderInterface* renderer = Toshi::TRenderInterface::GetRenderer();
    if (!renderer->FindOrphanedResource("SHTERRAIN", 0))
    {
        renderer = Toshi::TRenderInterface::GetRenderer();
        Toshi::TResource* parent = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(7));
        renderer->CreateResource(Toshi::TClass::Find("TTerrainShaderHAL", 0), "SHTERRAIN", parent)->Create();
    }
    AOptionLoadEvent event;
    m_pOptions->GetOptionLoadEmitter()->Throw(&event);
    m_pOptions->SaveOptions();
    m_pMoviePlayer = new Toshi::ABINKMoviePlayer;
    ResetOptions();
    m_pRootStateController->TransferControl(new AFrontEndSplashState(true, 0.0f));
    return Toshi::TTask::OnCreate();
}
