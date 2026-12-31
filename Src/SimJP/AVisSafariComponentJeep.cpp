// AVisSafariComponent: the jeep and its visitors.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AVisSafariComponent.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ADoorAnimation.h"
#include "ALocale.h"
#include "AMessagePopupState.h"
#include "ASoundManager.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASafariNetwork.h"
#include "ASafariNetworkManager.h"
#include "ASafariSteer.h"
#include "AUnitBuilding.h"
#include "AUnitVehicle.h"
#include "AVisitorInterface.h"
#include "PPropertyValue.h"
#include "TSystem.h"
#include "TLString.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern int g_8c566c;

AVisSafariComponent::AVisSafariComponent()
    : m_iSafariState(0), m_bRideRunning(false), m_bRideComplete(false), m_bLoadingVisitors(false), m_bUserControlled(false),
      m_fVisitorUnloadTime(0.0f), m_iFrontDoorAnimation(0), m_unk144(0.0f), m_unk14C(false), m_unk150(0), m_bUpgradeUmbrellas(false)
{
    m_pNetwork = 0;
}

AVisSafariComponent::~AVisSafariComponent()
{
    if (m_aoVisitorsInRide.Count() > 0)
    {
        DetachVisitorsFromRide();
    }
    if (m_bRideRunning == true)
    {
        m_oRideUnit->m_pUnit->GetSteer().StopSteeringEffect();
        m_oRideUnit->m_pUnit->UnitExitPark();
    }
    AParkManager::GetSafariNetworkManager()->RemoveSafariComponentReference(this);
    AParkManager::GetSafariNetworkManager()->RemoveNetwork(m_pNetwork);
    if (m_unk150)
    {
        m_unk150->Delete();
    }
}

bool AVisSafariComponent::IsPathAllowed(const AUnit& unit, int path)
{
    bool allowed = false;
    if ((unit.GetUnitFlags() & AUnit::UNITFLAG_VISITOR) && path != 3)
    {
        if (path == 1)
        {
            if (!CanRideBeOpen())
            {
                allowed = true;
            }
            else
            {
                allowed = !m_bEntryLocked;
            }
        }
        else if (path == 2)
        {
            if (!CanRideBeOpen())
            {
                if ((FindUserInList(unit) == -1) == true)
                {
                    allowed = true;
                }
                else if (m_iRideState != 2 && m_iRideState != 3 && m_iRideState != 4)
                {
                    allowed = true;
                }
            }
            else
            {
                allowed = !m_bExitLocked;
            }
        }
        else if (path == 0)
        {
            allowed = true;
        }
    }
    return allowed;
}

void AVisSafariComponent::UnitEnteredPath(AUnit& unit, int path)
{
    if (path != 1)
    {
        AVisRideComponent::UnitEnteredPath(unit, path);
    }
    else
    {
        static_cast<AVisitorInterface&>(unit).SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(0x10), true);
        m_fLastArrival = 0.0f;
        if (CanRideBeOpen() == true)
        {
            AddVisitor(unit);
        }
    }
}

void AVisSafariComponent::SetGarageDoorState(bool open)
{
    if (m_iFrontDoorAnimation != -1)
    {
        ADoorAnimation& door = static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(m_iFrontDoorAnimation));
        m_bGarageDoorOpen = open;
        if (open)
        {
            door.ForceDoorOpen();
        }
        else
        {
            door.ForceDoorClosed();
        }
    }
}

void AVisSafariComponent::RunPostCreatedGameState()
{
    PPropertyValue value;
    CreatePath(value);
    AMessagePopupState* popup = new AMessagePopupState(Toshi::TLString(), Toshi::TSystem::GetLocale()->Get(0x1472), true,
        static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
        static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
}

bool AVisSafariComponent::AttachVisitorsToRide()
{
    AUnitVehicle* jeep = GetJeep();
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(m_aoVisitorsInRide); it != m_aoVisitorsInRide.End(); ++it)
    {
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(AUnit::GetUnitFromProxy(*it));
        if (visitor)
        {
            visitor->SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(1), true);
            if (visitor->GetAnimatableObject()->IsAttached() == true)
            {
                visitor->GetAnimatableObject()->DetachFromUnit(0);
            }
            visitor->GetAnimatableObject()->AttachToUnit(jeep->GetAnimatableObject(), jeep->GetVisitorAttachPoint(), 0);
            visitor->SetVisible(false);
        }
    }
    return true;
}

void AVisSafariComponent::AttachRescuedVisitorToRide(AVisibleUnit* visitor)
{
    AAnimatableObject* object = visitor->GetAnimatableObject();
    AAnimatableObject* jeepObject = GetJeep()->GetAnimatableObject();
    object->AttachToUnit(jeepObject, GetJeep()->GetVisitorAttachPoint(), 0);
    visitor->GetAnimatableObject()->SetVisible(false);
}

void AVisSafariComponent::InitialiaseJeep()
{
    if (!m_bRideRunning)
    {
        SpawnJeep();
        m_bRideRunning = true;
        AUnit& rideUnit = *m_oRideUnit->m_pUnit;
        m_oEnclosureAnalyser.Create(rideUnit, 100.0f, 0.3f);
        m_oEnclosureAnalyser.FixQualities(true);
    }
    SetInitialJeepOrientation();
}

bool AVisSafariComponent::CommenceRide()
{
    if (m_bRideRunning)
    {
        if (m_iSafariState == SAFARISTATE_AT_DEPOT)
        {
            m_iSafariState = 1;
            SetGarageDoorState(true);
            m_fVisitorUnloadTime = 0.0f;
            static_cast<ASafariSteer&>(m_oRideUnit->m_pUnit->GetSteer()).WantsUserControl(m_bUserControlled);
            return true;
        }
        else if (StartRideWithoutVisitors() == true)
        {
            static_cast<ASafariSteer&>(GetJeep()->GetSteer()).WantsUserControl(true);
        }
    }
    return false;
}

bool AVisSafariComponent::DetachVisitorsFromRide()
{
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(m_aoVisitorsInRide); it != m_aoVisitorsInRide.End(); ++it)
    {
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(AUnit::GetUnitFromProxy(*it));
        if (visitor)
        {
            visitor->SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(1), false);
            visitor->GetAnimatableObject()->DetachFromUnit(0);
            visitor->SetVisible(true);
        }
    }
    return true;
}

bool AVisSafariComponent::UpdateVisitorsOnRide(float deltaTime)
{
    m_oEnclosureAnalyser.OnUpdate(deltaTime);
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(m_aoVisitorsInRide); it != m_aoVisitorsInRide.End(); ++it)
    {
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(AUnit::GetUnitFromProxy(*it));
        if (visitor)
        {
            m_oEnclosureAnalyser.UpdateVisitorExperience(*visitor, deltaTime);
        }
    }
    return true;
}

void AVisSafariComponent::PurchaseNewUnit()
{
    int cost = g_8c566c;
    AUnitVehicle* jeep = static_cast<AUnitVehicle*>(AUnit::GetUnitFromProxy(m_oRideUnit));
    InitialiaseJeep();
    jeep->ResetJeep();
    m_iSafariState = 4;
    m_unk14C = false;
    ResetRide();
    AParkManager::GetPlayerInfo()->HaveCost(cost, static_cast<APlayerInfo::MoneyType>(5));
}

bool AVisSafariComponent::CanRideBeOpen()
{
    if (m_bRideRunning && m_pNetwork->IsNetworkComplete(m_oSafariStart, m_oSafariStart) && !IsPreventedByWeather()
        && m_iSafariState != SAFARISTATE_DESTROYED)
    {
        if (!AParkManager::GetParkManager()->IsEmergencyMode())
        {
            return true;
        }
    }
    return false;
}

void AVisSafariComponent::UpdateBuildingStatus()
{
    AVisRideComponent::UpdateBuildingStatus();
    int status = m_eBuildingStatus;
    if (status == 0)
    {
        if (!m_bRideRunning)
        {
            status = 6;
        }
        else if (!m_pNetwork->IsNetworkComplete(m_oSafariStart, m_oSafariStart))
        {
            status = 5;
        }
        else if (IsPreventedByWeather())
        {
            status = 4;
        }
        else if (AParkManager::GetParkManager()->IsEmergencyMode() == true)
        {
            status = 7;
        }
        else
        {
            switch (m_iSafariState)
            {
            case 0:
                status = 1;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                status = 2;
                break;
            case SAFARISTATE_DESTROYED:
                status = 6;
                break;
            }
        }
    }
    m_eBuildingStatus = status;
}

// Asks whether the jeep shall be bought, or tells why it cannot be bought now
void AVisSafariComponent::PurchaseJeep(const PPropertyValue& value)
{
    AUnitVehicle* jeep = static_cast<AUnitVehicle*>(m_oRideUnit.Get() == 0 ? 0 : m_oRideUnit->m_pUnit);
    if ((jeep->IsJeepInactive() || m_iSafariState == 6) && (jeep->m_ucVehicleFlags & 0x10) == 0x10)
    {
        if (g_8c566c <= AParkManager::GetPlayerInfo()->GetPlayerMoney())
        {
            Toshi::TLString cost = ALocale::FormatMoney(g_8c566c);
            Toshi::TLString message = ALocale::FormatTags(0x244A, PPropertyValue(cost));
            ConfirmUnitPurchase(message);
        }
        else
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
            AMessagePopupState* popup = new AMessagePopupState(
                Toshi::TSystem::GetLocale()->Get(0x1082), Toshi::TSystem::GetLocale()->Get(0x1083), true,
                static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
            g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
        }
    }
    else
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
        AMessagePopupState* popup = new AMessagePopupState(
            Toshi::TSystem::GetLocale()->Get(0x1009), Toshi::TSystem::GetLocale()->Get(0x1085), true,
            static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
}
