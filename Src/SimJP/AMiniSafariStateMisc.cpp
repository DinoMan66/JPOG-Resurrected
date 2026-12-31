// AMiniSafariState: the end of the shooting and of the mini game.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMiniSafariState.h"
#include "ALocale.h"
#include "ASteer.h"
#include "PPropertyValue.h"
#include "TMath.h"
#include "AUnitVehicle.h"
#include "AScopeCamera.h"
#include "TLString.h"
#include "AGUISystem.h"
#include "AMiniGameState.h"
#include "AMusicManager.h"

void AMiniSafariState::ClearState_Shoot()
{
    AMiniGameState::SetState_Shoot();
    HideAllHUDElements();
}

void AMiniSafariState::OnRemoval()
{
    AMiniGameState::OnRemoval();
    if (AMusicManager::GetInstance()->m_eCurrentTrack == 0x11)
    {
        AMusicManager::GetInstance()->EndCurrentTrack();
    }
}

void AMiniSafariState::HideAllHUDElements()
{
    GetMessageHUD()->SetLocalisedMessage(Toshi::TLString(), 3);
    GetMessageHUD()->SetLocalisedMessage(Toshi::TLString(), 0);
    GetMessageHUD()->SetLocalisedMessage(Toshi::TLString(), 1);
    GetMessageHUD()->SetLocalisedMessage(Toshi::TLString(), 2);
    GetMessageHUD()->SetVisible(false);
    m_bShowRadar = false;
    m_oRadarHud.SetVisible(false);
    m_oRadarHud.vf16(false);
    m_bShowStats = false;
    m_oStatsHud.SetVisible(false);
    m_oTimeLeftHud.SetVisible(false);
    m_oTimeLeftHud.SetPosition(AGUISystem::SCREEN_MARGIN_LEFT + 8, AGUISystem::SCREEN_MARGIN_TOP + 8);
    m_oScoreHud.SetVisible(false);
    m_oJeepsLeftHud.SetVisible(false);
}

void AMiniSafariState::SetState_Shoot()
{
    AMiniGameState::SetState_Shoot();
    AUnitVehicle* vehicle = static_cast<AUnitVehicle*>(GetOwner());
    HideAllHUDElements();
    AScopeCamera* camera = GetScopeCamera();
    camera->SetHorizBoundAngle(0.0f);
    camera->SetVertBoundAngleUp(Toshi::TMath::HALF_PI / 2.0f);
    camera->SetVertBoundAngleDown(Toshi::TMath::HALF_PI / 1.25f);
    camera->SetFacing(vehicle->GetSteer().GetFacingDir());
    SetCurrentTarget(static_cast<Target*>(0));
    SetScopeZoomScale(1.0f);
    SetScopeZoomLevel(GetScopeZoomLevel(), false, true);
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0x46), static_cast<AGUICommands::eSimJPCommandEnum>(0x25));
    vehicle->SoundState_StopEngine();
}
