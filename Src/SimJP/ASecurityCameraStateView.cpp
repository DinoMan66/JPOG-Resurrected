// ASecurityCameraState: the view through a security camera.
#include "ASecurityCameraState.h"
#include "ASecurityCameraComponent.h"
#include "AScopeCamera.h"
#include "AActiveUnit.h"
#include "AUnit.h"
#include "TNewDelete.h"

ASecurityCameraState::ASecurityCameraState(Toshi::TManagedPtr<AUnitProxy> unit)
    : AMiniGameState(unit), m_pCameraComponent(0), m_eCameraViewState(static_cast<CameraViewState>(1)), m_unk78C(0.0f)
{
    m_pCameraComponent = const_cast<ASecurityCameraComponent*>(static_cast<const ASecurityCameraComponent*>(
        static_cast<const AVisibleUnit*>(unit->GetUnit())->GetComponent(ASecurityCameraComponent::m_sClass)));
}

ASecurityCameraState::ASecurityCameraState(AUnit* unit)
    : AMiniGameState(unit), m_pCameraComponent(0), m_eCameraViewState(static_cast<CameraViewState>(1)), m_unk78C(0.0f)
{
    m_pCameraComponent = const_cast<ASecurityCameraComponent*>(static_cast<const ASecurityCameraComponent*>(
        static_cast<const AVisibleUnit*>(unit)->GetComponent(ASecurityCameraComponent::m_sClass)));
}

void ASecurityCameraState::OnInsertion()
{
    AMiniGameState::OnInsertion();
    LoadOverlayTextures();
    m_unk54 = false;
    m_bShowTimeLeft = false;
    m_bShowScore = false;
    m_bShowRadar = false;
    m_bShowStats = false;
    m_bTargettingRectical = false;
    m_pCameraComponent->m_bForceFacingUpdate = true;
}

void ASecurityCameraState::OnActivate()
{
    AMiniGameState::OnActivate();
    AttachScopeCamera();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
}

bool ASecurityCameraState::ProcessInput_View(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    if (m_eCameraViewState == 0)
    {
        return AMiniGameState::ProcessInput_View(event, map);
    }
    bool isMovement = true;
    if (event->GetEventType() != 3)
    {
        isMovement = false;
    }
    if (!isMovement)
    {
        return AMiniGameState::ProcessInput_View(event, map);
    }
    return true;
}

void ASecurityCameraState::AutomaticCameraControl(float deltaTime)
{
    Toshi::TVector2 facing = m_pCameraComponent->CameraFacing();
    Toshi::TVector3 facing3D = facing.GetVector3XZ();
    GetScopeCamera()->SetFacing(facing3D);
}
