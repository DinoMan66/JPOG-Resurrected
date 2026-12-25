// AVisRideComponent: an attraction that carries visitors on a ride.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisRideComponent.h"
#include "APhotoAlbum.h"

extern APhotoAlbum* g_850044;
#include "AUnitBuilding.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "ADialogClasses.h"
#include "AModalDialogState.h"
#include "ARootStateController.h"
#include "AParkManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AUnitSelection.h"
#include "ADefaultState.h"
#include "AStateClasses.h"
#include "ASelectState.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FACTORY(AVisRideComponent)

bool AVisRideComponent::PostRideComplete()
{
    return true;
}

bool AVisRideComponent::PreRideComplete()
{
    return true;
}








bool AVisRideComponent::IsQueueFull()
{
    return m_iNumQueued >= m_iMaxQueued;
}

bool AVisRideComponent::IsRideFull()
{
    return m_aoVisitorsInRide.Count() >= m_iMaxOnRide;
}

AUnit* AVisRideComponent::GetStrandedVisitorsForIndex(const int& index)
{
    return 0;
}

void AVisRideComponent::RemoveContainedVisitors()
{
    m_aoVisitorsInRide.RemoveAll();
}








AVisitorInterface::VisitorDrive AVisRideComponent::GetPrimaryVisitorDrive() const
{
    return static_cast<AVisitorInterface::VisitorDrive>(3);
}

void AVisRideComponent::PostDeserialiseLink()
{
}

void AVisRideComponent::ModifyBuildingStatus(const PPropertyValue& value)
{
    if (GetOwnerBuilding()->IsOverrideFlagSet(static_cast<AUnitBuilding::OverrideStatus>(1)))
    {
        GetOwnerBuilding()->ClearOverrideFlag(static_cast<AUnitBuilding::OverrideStatus>(1));
    }
    else
    {
        GetOwnerBuilding()->SetOverrideFlag(static_cast<AUnitBuilding::OverrideStatus>(1));
    }
}

void AVisRideComponent::CanViewPhotos(bool& visible, bool& enabled)
{
    visible = enabled = g_850044->m_bDialogEnabled;
}

// The named properties that the dialogs read and change.
void __stdcall AVisRideComponent::InitialiseStatic()
{
    g_8b6db0.Initialise(&g_8b6f10);
    g_8b6db0.AddAccessor("Status",
        static_cast<AAccessor::GetFunction>(&AVisRideComponent::GetGUIBuildingStatus),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisRideComponent::CanModifyBuildingStatus),
        static_cast<AAccessor::SetFunction>(&AVisRideComponent::ModifyBuildingStatus));
    g_8b6db0.AddAccessor("JumpToUnit",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisRideComponent::CanJumpToUnit),
        static_cast<AAccessor::SetFunction>(&AVisRideComponent::JumpToUnit));
    g_8b6db0.AddAccessor("LastDinoEvent",
        static_cast<AAccessor::GetFunction>(&AVisRideComponent::GetLastDinoEvent));
}

void AVisRideComponent::CanModifyBuildingStatus(bool& visible, bool& enabled)
{
    bool canModify = (GetOwnerBuilding()->GetOverrideFlags() & 6) == 0;
    enabled = canModify;
    visible = canModify;
}

void AVisRideComponent::ViewPhotos(const PPropertyValue& value)
{
    AModalDialogState* state = new AModalDialogState(&APhotoAlbumDialog::m_sClass);
    static_cast<APhotoAlbumDialog*>(state->GetDialog())->AttachPhotoAlbum(AParkManager::GetPhotoAlbum());
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(state);
}

void AVisRideComponent::JumpTo(AUnit* unit)
{
    AUnitSelection* selection = AParkManager::GetUnitSelection();
    ARootState* state = g_oTheApp.GetRootTask()->GetRootStateController()->FindExistingState(ADefaultState::m_sClass);
    selection->SetSelectedUnit(unit);
    Toshi::TManagedPtr<AUnitProxy> proxy(unit->m_oProxy);
    state->TransferControl(new ASelectState(proxy));
}

bool __stdcall AVisRideComponent::OnPurchaseMessage(AVisRideComponent* component, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        component->PurchaseNewUnit();
    }
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    return true;
}
