// ASecurityCameraState: the state in which the player looks through a security camera.
#include "ASecurityCameraState.h"
#include "TNewDelete.h"
#include "ASecurityCameraComponent.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(ASecurityCameraState)

void ASecurityCameraState::ToggleRecordIcon()
{
    m_bRecordIconOn = false;
}

ASecurityCameraState::~ASecurityCameraState()
{
}

void ASecurityCameraState::OnRemoval()
{
    AMiniGameState::OnRemoval();
    m_pCameraComponent->m_bForceFacingUpdate = false;
}

bool ASecurityCameraState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    return AMiniGameState::ProcessCommand(command, widget);
}
