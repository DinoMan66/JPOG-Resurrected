// AVisBalloonComponent: when the balloon next comes down.
#include "AVisBalloonComponent.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AMessagePopupState.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "PPropertyValue.h"

extern AApplication g_oTheApp;

void AVisBalloonComponent::CalcNextCrashTime()
{
    m_fTimeUntilCrash = g_oApplication.GetRootTask()->GetRandom().GetFloat2() * 300.0f + 600.0f;
}

void AVisBalloonComponent::PostDeserialiseLink()
{
    if (m_iBalloonState && !m_oBalloon.IsValid())
    {
        SpawnBalloon();
    }
    if (BalloonExists())
    {
        for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoVisitorsInRide.Begin(); it.IsValid(); ++it)
        {
            AUnit* visitor = AUnit::GetUnitFromProxy(*it);
            if (visitor)
            {
                AttachUnit(visitor);
            }
        }
        bool open = m_bBalloonDoorOpen;
        m_bBalloonDoorOpen = !open;
        SetBalloonDoorOpen(open);
    }
    m_aoStrandedVisitors.Clear();
}

void AVisBalloonComponent::CreatePath(const PPropertyValue&)
{
    Toshi::TVector3 position = GetOwnerBuilding()->GetSteer().GetPosition();
    Toshi::TVector3 facing = GetOwnerBuilding()->GetSteer().GetFacingDir();
    ACameraManager::GetCameraManager()->GetActiveCamera()->SetFocalPoint(position - facing * 8.0f, true);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    AUnit* unit = m_pOwner->m_pUnit;
    m_bPathComplete = false;
    ARootStateController* controller = g_oTheApp.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ABalloonWaypointState(*unit, m_oWaypoints));
}
