// AVisBalloonComponent: the balloon ride attraction.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisBalloonComponent.h"
#include "TNewDelete.h"
#include "AUnit.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AMessagePopupState.h"
#include "TSystem.h"
#include "PPropertyValue.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "AWeatherManager.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AVisBalloonComponent)

AEnclosureAnalyser* AVisBalloonComponent::GetEnclosureAnalyser()
{
    return &m_oEnclosureAnalyser;
}

void AVisBalloonComponent::AttachRescuedVisitorToRide(AVisibleUnit* visitor)
{
}

Toshi::TManagedPtr<AUnitProxy>& AVisBalloonComponent::GetRideUnit()
{
    return m_oBalloon;
}

bool AVisBalloonComponent::HasPostCreatedGameState()
{
    return true;
}

AAccessorTable* AVisBalloonComponent::GetAccessorTable()
{
    return &g_8b6f70;
}

bool AVisBalloonComponent::IsCloseRideWeather() const
{
    if (g_8500a0->m_eCurrentWeather == 2 || g_8500a0->m_eCurrentWeather == 3)
    {
        return true;
    }
    return false;
}

void AVisBalloonComponent::CanPurchaseBalloon(bool& visible, bool& enabled)
{
    visible = m_iBalloonState == 0;
}

void AVisBalloonComponent::CanJumpToUnit(bool& visible, bool& enabled)
{
    visible = m_oBalloon != 0 ? true : false;
}

void AVisBalloonComponent::CanCreatePath(bool& visible, bool& enabled)
{
    visible = m_iBalloonState == 0 || m_iBalloonState == 1;
}

bool AVisBalloonComponent::IsRideComplete()
{
    if (m_unkC0 && m_iBalloonState == 1)
    {
        return true;
    }
    return false;
}

void AVisBalloonComponent::SetTimeUntilCrash(float time)
{
    m_fTimeUntilCrash = time;
}

void AVisBalloonComponent::SetPathComplete()
{
    m_bPathComplete = true;
}

bool AVisBalloonComponent::PostRideComplete()
{
    bool complete = false;
    if (!IsBalloonDoorAnimPlaying())
        complete = true;
    return complete;
}

bool AVisBalloonComponent::PreRideComplete()
{
    bool complete = false;
    if (!IsBalloonDoorAnimPlaying())
        complete = true;
    return complete;
}

AUnitStaff* AVisBalloonComponent::GetBalloonUnit() const
{
    return GetBalloon();
}

bool AVisBalloonComponent::BalloonExists() const
{
    return (m_oBalloon == 0 ? 0 : m_oBalloon->m_pUnit) != 0;
}

// The named properties that the dialogs read and change.
void __stdcall AVisBalloonComponent::InitialiseStatic()
{
    g_8b6f70.Initialise(&g_8b6db0);
    g_8b6f70.AddAccessor("SetWaypoint",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisBalloonComponent::CanCreatePath),
        static_cast<AAccessor::SetFunction>(&AVisBalloonComponent::CreatePath));
    g_8b6f70.AddAccessor("PurchaseBalloon",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisBalloonComponent::CanPurchaseBalloon),
        static_cast<AAccessor::SetFunction>(&AVisBalloonComponent::PurchaseBalloon));
    g_8b6f70.AddAccessor("ViewPhotos",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisBalloonComponent::CanViewPhotos),
        static_cast<AAccessor::SetFunction>(&AVisBalloonComponent::ViewPhotos));
    g_8b6f70.AddAccessor("ViolentExperience",
        static_cast<AAccessor::GetFunction>(&AVisBalloonComponent::GetViolentExperience));
    g_8b6f70.AddAccessor("NonviolentExperience",
        static_cast<AAccessor::GetFunction>(&AVisBalloonComponent::GetNonviolentExperience));
    g_8b6f70.AddAccessor("EnvironmentExperience",
        static_cast<AAccessor::GetFunction>(&AVisBalloonComponent::GetEnvironmentExperience));
    g_8b6f70.AddAccessor("ExperienceScore",
        static_cast<AAccessor::GetFunction>(&AVisBalloonComponent::GetExperienceScore));
}

// Counts down to the next crash; true once it is due.
bool AVisBalloonComponent::UpdateCrashProbability(float deltaTime)
{
    m_fTimeUntilCrash -= deltaTime;
    return m_fTimeUntilCrash < 0.0f;
}

void AVisBalloonComponent::JumpToUnit(const PPropertyValue& value)
{
    ASoundManager::GetInstance()->PlaySound(0x2AD);
    JumpTo(GetBalloon());
}

// The door anim state is 40; the door is raised to open it (name: string)
void AVisBalloonComponent::SetBalloonDoorOpen(bool open)
{
    if (open != m_bBalloonDoorOpen)
    {
        m_bBalloonDoorOpen = open;
        GetBalloon()->GetAnimatableObject()->PlayAnim(static_cast<OBJECT_ANIM_STATES>(40), open ? m_scoDoorUpAnimName : m_scoDoorDownAnimName, false, false);
    }
}

bool AVisBalloonComponent::IsBalloonDoorAnimPlaying() const
{
    return GetBalloon()->GetAnimatableObject()->IsAnimExplicitPlaying(static_cast<OBJECT_ANIM_STATES>(40), m_bBalloonDoorOpen ? m_scoDoorUpAnimName : m_scoDoorDownAnimName, false);
}

// The balloon crashes only while it flies, in bad weather and over open land
bool AVisBalloonComponent::CanCrashBalloon()
{
    if (!m_oBalloon.IsValid())
    {
        return false;
    }
    AWeatherManager::WEATHERTYPE weather = AParkManager::GetWeatherManager()->GetCurrentWeather();
    bool canCrash = true;
    canCrash &= m_iBalloonState == 4 || m_iBalloonState == 2;
    canCrash &= weather == 3 || weather == 2;
    Toshi::TVector3 position(GetBalloon()->GetSteer().GetPosition());
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    canCrash &= !terrain->IsBuilding(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.z))
        && !terrain->IsRoad(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.z))
        && !terrain->IsWater(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.z));
    return canCrash;
}
