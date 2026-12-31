// AStateClasses: class registration functions of the game states.
#include "AMessagePopup.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "PGUIButton.h"
#include "AGameState.h"
#include "AUnitBuilding.h"
#include "AParkManager.h"
#include "ATurretComponent.h"
#include "ARootTask.h"
#include "AGameController.h"
#include "AGameDialog.h"
#include "ADialogClasses.h"
#include "AUnit.h"
#include "AHeadOfficeDialogState.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ABalloonWaypointState)

TOSHI_DEFINE_CLASS_FUNCTIONS(ABuildingCamState)

void __stdcall ACreditsState::DeinitialiseStatic()
{
}

void __stdcall ACreditsState::InitialiseStatic()
{
}

TClass& ACreditsState::GetClass() const
{
    return m_sClass;
}

void __stdcall ADemoState::DeinitialiseStatic()
{
}

void __stdcall ADemoState::InitialiseStatic()
{
}

TClass& ADemoState::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(ADemolishState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AEndGamePopupState)

void __stdcall AFrontEndDemoState::DeinitialiseStatic()
{
}

void __stdcall AFrontEndDemoState::InitialiseStatic()
{
}

TClass& AFrontEndDemoState::GetClass() const
{
    return m_sClass;
}

void __stdcall AFrontEndMainMenuState::DeinitialiseStatic()
{
}

void __stdcall AFrontEndMainMenuState::InitialiseStatic()
{
}

TClass& AFrontEndMainMenuState::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AFrontEndOptionsState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AFrontEndState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AGameLoaderState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AGatePlacementState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AHeadOfficeDialogState)

void __stdcall ALoadSaveStateWin::DeinitialiseStatic()
{
}

void __stdcall ALoadSaveStateWin::InitialiseStatic()
{
}

TClass& ALoadSaveStateWin::GetClass() const
{
    return m_sClass;
}

void __stdcall ALostControllerState::DeinitialiseStatic()
{
}

void __stdcall ALostControllerState::InitialiseStatic()
{
}

TClass& ALostControllerState::GetClass() const
{
    return m_sClass;
}

void __stdcall AMailReadingState::DeinitialiseStatic()
{
}

void __stdcall AMailReadingState::InitialiseStatic()
{
}

TClass& AMailReadingState::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AMessagePopupState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniBalloonState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AParkManagerDialogState)

void __stdcall ATriggerPlaceState::DeinitialiseStatic()
{
}

void __stdcall ATriggerPlaceState::InitialiseStatic()
{
}

TClass& ATriggerPlaceState::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(ATurretControlState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitMaintenanceState)

TOSHI_DEFINE_CLASS_FUNCTIONS(AWallAddonPlacementState)

Toshi::TObject* __stdcall AFrontEndDemoState::CreateObjectInPlace(void* memory)
{
    return new (memory) AFrontEndDemoState;
}

Toshi::TObject* __stdcall AFrontEndDemoState::CreateObject()
{
    return new AFrontEndDemoState;
}

Toshi::TObject* __stdcall AFrontEndMainMenuState::CreateObjectInPlace(void* memory)
{
    return new (memory) AFrontEndMainMenuState;
}

Toshi::TObject* __stdcall AFrontEndMainMenuState::CreateObject()
{
    return new AFrontEndMainMenuState;
}

Toshi::TObject* __stdcall ADemoState::CreateObjectInPlace(void* memory)
{
    return new (memory) ADemoState;
}

Toshi::TObject* __stdcall ADemoState::CreateObject()
{
    return new ADemoState;
}

Toshi::TObject* __stdcall ALoadSaveStateWin::CreateObjectInPlace(void* memory)
{
    return new (memory) ALoadSaveStateWin;
}

Toshi::TObject* __stdcall ALoadSaveStateWin::CreateObject()
{
    return new ALoadSaveStateWin;
}

Toshi::TObject* __stdcall AMailReadingState::CreateObjectInPlace(void* memory)
{
    return new (memory) AMailReadingState;
}

Toshi::TObject* __stdcall AMailReadingState::CreateObject()
{
    return new AMailReadingState;
}

Toshi::TObject* __stdcall ATriggerPlaceState::CreateObjectInPlace(void* memory)
{
    return new (memory) ATriggerPlaceState;
}

Toshi::TObject* __stdcall ATriggerPlaceState::CreateObject()
{
    return new ATriggerPlaceState;
}

Toshi::TObject* __stdcall ALostControllerState::CreateObjectInPlace(void* memory)
{
    return new (memory) ALostControllerState;
}

Toshi::TObject* __stdcall ALostControllerState::CreateObject()
{
    return new ALostControllerState;
}

void AFrontEndDemoState::OnDeactivate()
{
    ARootState::OnDeactivate();
}

void AFrontEndDemoState::OnActivate()
{
    ARootState::OnActivate();
}

void AFrontEndOptionsState::OnDeactivate()
{
    AModalDialogState::OnDeactivate();
}

void AFrontEndOptionsState::OnActivate()
{
    AModalDialogState::OnActivate();
}

void AFrontEndOptionsState::OnRemoval()
{
    AModalDialogState::OnRemoval();
}

void ADemolishState::OnDeactivate()
{
    AScrollingState::OnDeactivate();
}

void ADemolishState::OnActivate()
{
    AScrollingState::OnActivate();
}

void AGameLoaderState::OnDeactivate()
{
    ARootState::OnDeactivate();
}

void AGameLoaderState::OnActivate()
{
    ARootState::OnActivate();
}

void AGameLoaderState::OnRemoval()
{
    ARootState::OnRemoval();
}

void AGatePlacementState::OnDeactivate()
{
    AScrollingState::OnDeactivate();
}

void ALoadSaveStateWin::OnRemoval()
{
    ALoadSaveState::OnRemoval();
}

void AMailReadingState::OnRemoval()
{
    AGameState::OnRemoval();
}

void AMiniBalloonState::OnDeactivate()
{
    AMiniGameState::OnDeactivate();
}

void AMiniBalloonState::OnActivate()
{
    AMiniGameState::OnActivate();
}

void AMiniBalloonState::OnRemoval()
{
    AMiniGameState::OnRemoval();
}

void AUnitMaintenanceState::OnDeactivate()
{
    AFollowState::OnDeactivate();
}

void ALostControllerState::OnDeactivate()
{
    ARootState::OnDeactivate();
}

void ALostControllerState::OnActivate()
{
    ARootState::OnActivate();
}

void AMessagePopupState::OnDeactivate()
{
    AModalDialogState::OnDeactivate();
}

void AHeadOfficeDialogState::OnDeactivate()
{
    AModalDialogState::OnDeactivate();
}

bool AMailReadingState::OnUpdate(float deltaTime)
{
    return ARootState::OnUpdate(deltaTime);
}

bool AUnitMaintenanceState::OnUpdate(float deltaTime)
{
    return AFollowState::OnUpdate(deltaTime);
}

bool ALostControllerState::OnUpdate(float deltaTime)
{
    return ARootState::OnUpdate(deltaTime);
}

Toshi::TObject* __stdcall ACreditsState::CreateObjectInPlace(void* memory)
{
    return new (memory) ACreditsState;
}

void AMessagePopupState::SetMessage(Toshi::TLString const& message)
{
    static_cast<AMessagePopup*>(m_pDialog)->SetMessage(message);
}

void AMessagePopupState::SetHeading(Toshi::TLString const& heading)
{
    static_cast<AMessagePopup*>(m_pDialog)->SetHeading(heading);
}

bool __stdcall ALoadSaveStateWin::OnSelectButton(ALoadSaveStateWin* self, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    self->HandleSelect();
    return true;
}

bool ACreditsState::ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* map)
{
    return ARootState::ProcessInput(event, map);
}

bool ABalloonWaypointState::ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* map)
{
    return AScrollingState::ProcessInput(event, map);
}

bool ABalloonWaypointState::OnPreRenderEventHandler(ABalloonWaypointState* state, ARenderer* renderer, ARenderer::PreRenderEvent* event)
{
    return state->OnPreRenderEvent(renderer, event);
}

AFrontEndState::AFrontEndState()
{
}

// A front end screen cannot sit on top of the game
bool AFrontEndState::ParentAllowed(ARootState& parent)
{
    return !parent.IsA(AGameState::m_sClass);
}

AFrontEndState::~AFrontEndState()
{
}


AFrontEndOptionsState::AFrontEndOptionsState(const Toshi::TClass* dialogClass)
    : AModalDialogState(dialogClass)
{
    m_unk4C = dialogClass;
}

AFrontEndOptionsState::~AFrontEndOptionsState()
{
}

AGameLoaderState::AGameLoaderState(AGameController*& controller)
{
    m_unk48 = &controller;
}

AGameLoaderState::~AGameLoaderState()
{
}

ABuildingCamState::ABuildingCamState(AUnit* unit)
    : AMiniGameState(unit)
{
    m_iCamera = 0;
    m_iNumCameras = 1;
}

ABuildingCamState::~ABuildingCamState()
{
}

ADemoState::ADemoState()
{
    m_eMode = static_cast<DEMOMODE>(0);
    m_uiActions = 0;
    m_fTimeLeft = 0.0f;
    m_iStep = 0;
}

ADemoState::~ADemoState()
{
}

AEndGamePopupState::~AEndGamePopupState()
{
}

AParkManagerDialogState::~AParkManagerDialogState()
{
}

ATriggerPlaceState::~ATriggerPlaceState()
{
}

ATurretControlState::ATurretControlState(AUnit* unit)
    : ASecurityCameraState(unit)
{
    m_unk798 = 0;
}

ATurretControlState::~ATurretControlState()
{
}

AWallAddonPlacementState::~AWallAddonPlacementState()
{
}

AMiniBalloonState::AMiniBalloonState(AUnit* unit)
    : AMiniGameState(unit)
{
}

AMiniBalloonState::~AMiniBalloonState()
{
}

int AFrontEndState::sm_iFERefCount;

void AFrontEndState::OnRemoval()
{
    sm_iFERefCount--;
    if (sm_iFERefCount == 0)
    {
        g_oApplication.GetRootTask()->UnloadFrontEndController();
    }
    ARootState::OnRemoval();
}

void AFrontEndState::OnInsertion()
{
    ARootState::OnInsertion();
    if (sm_iFERefCount != 0)
    {
        sm_iFERefCount++;
        return;
    }
    g_oApplication.GetRootTask()->LoadFrontEndController();
    sm_iFERefCount = 1;
}

bool __stdcall AMailReadingState::OnGotoButton(AMailReadingState* state, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    state->ProcessCommand((AGUICommands::eSimJPCommandEnum)0x84, button);
    return true;
}

bool __stdcall AMailReadingState::OnDeleteButton(AMailReadingState* state, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    state->ProcessCommand((AGUICommands::eSimJPCommandEnum)0x83, button);
    return true;
}

// The building the camera looked into opens again when the state ends.
void ABuildingCamState::OnDeactivate()
{
    static_cast<AUnitBuilding*>(GetOwner())->SetBuildingClosed(false);
    AMiniGameState::OnDeactivate();
}

void AHeadOfficeDialogState::OnRemoval()
{
    AParkManager::SafePause(false);
    AModalDialogState::OnRemoval();
}

// The lost-controller screen draws whatever state it covers.
void ALostControllerState::Render()
{
    m_pParent->Render();
}

void ATurretControlState::OnRemoval()
{
    ASecurityCameraState::OnRemoval();
    ATurretComponent* turret = static_cast<ATurretComponent*>(GetCameraComponent());
    if (turret != 0)
    {
        turret->ShowCameraAttachment();
        turret->LowerTurret();
        turret->SetState_AutoControlled();
        turret->StopServoMotorSounds();
    }
}

bool ATurretControlState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    return command == 0x87 || ASecurityCameraState::ProcessCommand(command, widget);
}

void ATurretControlState::OnDeactivate()
{
    ASecurityCameraState::OnDeactivate();
    g_oApplication.GetRootTask()->GetGameController()->UseCameraManagerAsTarget(false);
}

void ATurretControlState::OnInsertion()
{
    ASecurityCameraState::OnInsertion();
    SetCameraViewState((CameraViewState)0);
    static_cast<ATurretComponent*>(GetCameraComponent())->RaiseTurret();
}

void AHeadOfficeDialogState::OnActivate()
{
    AModalDialogState::OnActivate();
    if (&m_pDialog->GetClass() == &AHeadOfficeGameEventDialog::m_sClass)
    {
        static_cast<AHeadOfficeGameEventDialog*>(m_pDialog)->ActivateSoundEvent();
    }
}

void AUnitMaintenanceState::OnActivate()
{
    if (m_pSelectedUnit->GetUnit())
    {
        AFollowState::OnActivate();
        return;
    }
    RemoveSelf();
}
