// AVisRideComponent: an attraction that carries visitors on a ride.
#include "AVisRideComponent.h"
#include "APhotoAlbum.h"

extern APhotoAlbum* g_850044;
#include "AUnitBuilding.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisRideComponent)

bool AVisRideComponent::PostRideComplete()
{
    return true;
}

bool AVisRideComponent::PreRideComplete()
{
    return true;
}

int AVisRideComponent::GetRideState()
{
    return m_iRideState;
}

int AVisRideComponent::GetVisitorsInQueCount() const
{
    return m_iNumQueued;
}

bool AVisRideComponent::IsRideExitLocked()
{
    return m_bExitLocked;
}

bool AVisRideComponent::IsRideEntryLocked()
{
    return m_bEntryLocked;
}

void AVisRideComponent::SetRideExitLocked(bool locked)
{
    m_bExitLocked = locked;
}

void AVisRideComponent::SetRideEntryLocked(bool locked)
{
    m_bEntryLocked = locked;
}

AAccessorTable* AVisRideComponent::StaticGetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6db0);
}

bool AVisRideComponent::IsQueueFull()
{
    return m_iNumQueued >= m_iMaxQueued;
}

bool AVisRideComponent::IsRideFull()
{
    return m_iNumInRide >= m_iMaxOnRide;
}

AUnit* AVisRideComponent::GetStrandedVisitorsForIndex(const int& index)
{
    return 0;
}

void AVisRideComponent::RemoveContainedVisitors()
{
    m_iNumInRide = 0;
}

int AVisRideComponent::GetMaxVisitorsOnRideCount()
{
    return m_iMaxOnRide;
}

int AVisRideComponent::GetVisitorsStrandedCount()
{
    return m_iNumStranded;
}

int AVisRideComponent::GetTotalVisitorsInRideCount()
{
    return m_iNumInRide + m_iNumRescued;
}

int AVisRideComponent::GetRescuedUnitCount()
{
    return m_iNumRescued;
}

int AVisRideComponent::GetVisitorsInRideCount()
{
    return m_iNumInRide;
}

bool AVisRideComponent::StartRideWithoutVisitors()
{
    return m_bStartWithoutVisitors;
}

void AVisRideComponent::SetStartRideWithoutVisitors(bool start)
{
    m_bStartWithoutVisitors = start;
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
