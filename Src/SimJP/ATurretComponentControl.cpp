// ATurretComponent: the player takes over the turret.
#include "ATurretComponent.h"
#include "AStateClasses.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ASoundManager.h"
#include "AUnit.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void ATurretComponent::ControlTurret(const PPropertyValue& value)
{
    if (CanControlGun())
    {
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(5), static_cast<ASoundManager::VOICETYPE>(6));
        SetState_UserControlled();
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(new ATurretControlState(m_pOwner->m_pUnit));
    }
}
