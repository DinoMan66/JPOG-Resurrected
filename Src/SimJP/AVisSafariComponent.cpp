// AVisSafariComponent: the safari ride attraction with its jeep.
#include "AAccessorTable.h"
#include "AUnitBuilding.h"
#include "ABaseAccessor.h"
#include "AVisSafariComponent.h"
#include "AMissionController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AWeatherManager.h"

extern AWeatherManager* g_8500a0;
#include "PPropertyValue.h"
#include "ASafariNetwork.h"
#include "ASafariNetworkManager.h"

extern ASafariNetworkManager* g_85009c;
#include "TNewDelete.h"
#include "ASoundManager.h"
#include "AUnit.h"
#include "ASafariSteer.h"
#include "AUnitVehicle.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AVisSafariComponent)

Toshi::TManagedPtr<AUnitProxy>& AVisSafariComponent::GetRideUnit()
{
    return m_oRideUnit;
}

bool AVisSafariComponent::HasPostCreatedGameState()
{
    return true;
}

AAccessorTable* AVisSafariComponent::GetAccessorTable()
{
    return &g_8b6d70;
}

AAccessorTable* AVisSafariComponent::StaticGetAccessorTable()
{
    return &g_8b6d70;
}

AEnclosureAnalyser* AVisSafariComponent::GetEnclosureAnalyser()
{
    return &m_oEnclosureAnalyser;
}

AVisitorInterface::VisitorDrive AVisSafariComponent::GetPrimaryVisitorDrive() const
{
    return static_cast<AVisitorInterface::VisitorDrive>(3);
}

Toshi::TVector2 AVisSafariComponent::GetSafariEnd()
{
    return m_oSafariStart;
}

Toshi::TVector2 AVisSafariComponent::GetSafariStart()
{
    return m_oSafariStart;
}

AUnitVehicle* AVisSafariComponent::GetJeep()
{
    return reinterpret_cast<AUnitVehicle*>(m_oRideUnit->m_pUnit);
}

bool AVisSafariComponent::IsRideComplete()
{
    return m_iSafariState == 5;
}

bool AVisSafariComponent::NetworkComplete()
{
    return false;
}

void AVisSafariComponent::InitialiseRoadNetwork()
{
}

void AVisSafariComponent::GarageHelp_EnableEntryArrow(bool enable)
{
}

void AVisSafariComponent::CanChangeUserControlledState(bool& visible, bool& enabled)
{
    visible = enabled = true;
}

void AVisSafariComponent::CanModifyPrice(bool& visible, bool& enabled)
{
    visible = m_iSafariState != 3;
}

void AVisSafariComponent::SwitchOffUserControlledState()
{
    m_bUserControlled = false;
}

const AHQualities* AVisSafariComponent::GetDinoHabitatQualities() const
{
    return &m_oEnclosureAnalyser.GetCurrentQualities();
}

const bool& AVisSafariComponent::IsGarageDoorOpen()
{
    return m_bGarageDoorOpen;
}

void AVisSafariComponent::CanCreatePath(bool& visible, bool& enabled)
{
    visible = m_iSafariState == 0 || !m_bRideRunning;
}

void AVisSafariComponent::CanDeletePath(bool& visible, bool& enabled)
{
    visible = m_iSafariState == 0 || !m_bRideRunning;
}

void AVisSafariComponent::CanJumpToUnit(bool& visible, bool& enabled)
{
    if (m_bRideRunning && m_iSafariState)
    {
        visible = true;
    }
    else
    {
        visible = false;
    }
}

void AVisSafariComponent::GetUserControlledState(PPropertyValue& value)
{
    value = m_bUserControlled;
}

void AVisSafariComponent::ModifyUserControlledState(const PPropertyValue& value)
{
    m_bUserControlled = !m_bUserControlled;
    if (m_bUserControlled == true)
    {
        g_85009c->SwitchUserControlledState(this);
    }
}

void AVisSafariComponent::SetUpgradeUmbrellas(const PPropertyValue& value)
{
    m_bUpgradeUmbrellas = value.GetBoolean();
}

void AVisSafariComponent::DeletePath(const PPropertyValue& value)
{
    m_pNetwork->ResetNetwork();
}

bool AVisSafariComponent::IsPreventedByWeather()
{
    int weather = g_8500a0->m_eCurrentWeather;
    if ((weather == 2 && !m_bUpgradeUmbrellas) || weather == 3)
        return true;
    return false;
}

Toshi::TManagedPtr<AUnitProxy> AVisSafariComponent::GetSafariJeep()
{
    return m_oRideUnit;
}

// The named properties that the dialogs read and change.
void __stdcall AVisSafariComponent::InitialiseStatic()
{
    g_8b6d70.Initialise(&g_8b6db0);
    g_8b6d70.AddAccessor("CreatePath",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisSafariComponent::CanCreatePath),
        static_cast<AAccessor::SetFunction>(&AVisSafariComponent::CreatePath));
    g_8b6d70.AddAccessor("ViewPhotos",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisSafariComponent::CanViewPhotos),
        static_cast<AAccessor::SetFunction>(&AVisSafariComponent::ViewPhotos));
    g_8b6d70.AddAccessor("DeletePath",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisSafariComponent::CanDeletePath),
        static_cast<AAccessor::SetFunction>(&AVisSafariComponent::DeletePath));
    g_8b6d70.AddAccessor("UserControlled",
        static_cast<AAccessor::GetFunction>(&AVisSafariComponent::GetUserControlledState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisSafariComponent::CanChangeUserControlledState),
        static_cast<AAccessor::SetFunction>(&AVisSafariComponent::ModifyUserControlledState));
    g_8b6d70.AddAccessor("ViolentExperience",
        static_cast<AAccessor::GetFunction>(&AVisSafariComponent::GetViolentExperience));
    g_8b6d70.AddAccessor("NonviolentExperience",
        static_cast<AAccessor::GetFunction>(&AVisSafariComponent::GetNonviolentExperience));
    g_8b6d70.AddAccessor("EnvironmentExperience",
        static_cast<AAccessor::GetFunction>(&AVisSafariComponent::GetEnvironmentExperience));
    g_8b6d70.AddAccessor("ExperienceScore",
        static_cast<AAccessor::GetFunction>(&AVisSafariComponent::GetExperienceScore));
    g_8b6d70.AddAccessor("PurchaseJeep",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisSafariComponent::CanPurchaseJeep),
        static_cast<AAccessor::SetFunction>(&AVisSafariComponent::PurchaseJeep));
    g_8b6d70.AddAccessor(new AUpgradeAccessor("ParkEntranceUmbrellas",
        static_cast<AAccessor::SetFunction>(&AVisSafariComponent::SetUpgradeUmbrellas)));
}

void AVisSafariComponent::JumpToUnit(const PPropertyValue& value)
{
    ASoundManager::GetInstance()->PlaySound(0x2AD);
    JumpTo(m_oRideUnit.Get()->GetUnit());
}

// A jeep can be bought for a safari ride in state 6, but not during a safari mission
void AVisSafariComponent::CanPurchaseJeep(bool& visible, bool& enabled)
{
    bool purchasable;
    if (m_iSafariState != 6)
    {
        purchasable = false;
    }
    else if (!g_oApplication.GetRootTask()->GetMissionController()->IsMissionSafari(-1))
    {
        purchasable = true;
    }
    else
    {
        purchasable = false;
    }
    visible = enabled = purchasable;
}

void AVisSafariComponent::PostDeserialiseLink()
{
    AVisRideComponent::PostDeserialiseLink();
    if (m_bRideRunning)
    {
        AUnitVehicle* jeep = static_cast<AUnitVehicle*>(m_oRideUnit->m_pUnit);
        jeep->SetOwnerComponent(this);
        ASafariSteer* steer = static_cast<ASafariSteer*>(jeep->m_pSteer);
        steer->AssignSafariNetwork(m_pNetwork);
        steer->SetRestPoint(m_vRestPoint);
        if (m_iSafariState != 3)
        {
            jeep->m_bSelectable = false;
        }
        else
        {
            jeep->m_bSelectable = true;
        }
    }
    SetGarageDoorState(m_bGarageDoorOpen);
}

// The jeep waits at the rest point, at a right angle to the building
void AVisSafariComponent::SetInitialJeepOrientation()
{
    AUnit* jeep = m_oRideUnit->m_pUnit;
    Toshi::TVector3 position = m_vRestPoint;
    Toshi::TVector3 facing = GetOwnerBuilding()->GetSteer().GetFacingDir();
    facing.RotateY(Toshi::TMath::PI / 2.0f);
    jeep->SetPosition(position);
    jeep->SetFacing(facing);
}
