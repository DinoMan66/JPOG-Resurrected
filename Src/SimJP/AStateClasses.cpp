// AStateClasses: class registration functions of the game states.
#include "AMessagePopup.h"
#include "AStateClasses.h"
#include "TNewDelete.h"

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
    m_pPopup->SetMessage(message);
}

void AMessagePopupState::SetHeading(Toshi::TLString const& heading)
{
    m_pPopup->SetHeading(heading);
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
    m_unk780 = 0;
    m_unk784 = 1;
}

ABuildingCamState::~ABuildingCamState()
{
}

ADemoState::ADemoState()
{
    m_unk48 = 0;
    m_unk4C = 0;
    m_unk50 = 0.0f;
    m_unk54 = 0;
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
