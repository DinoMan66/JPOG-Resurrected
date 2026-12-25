// AVisitorInterface: the states of a visitor.
#include "AVisitorInterface.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AAttachmentObject.h"
#include "ACreatureSteer.h"
#include "AFeatureInfo.h"
#include "AMoveAnimationSet.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "AServiceTarget.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "ASteer.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitIcons.h"
#include "AUnitManager.h"
#include "AUnitTraits.h"
#include "AVisComponent.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern int g_8c55bc;    // the lowest attraction start level
extern int g_8c55c0;    // the highest attraction start level
extern int g_8c56fc;    // the time a ranger may take to rescue a visitor
void __stdcall AVisitorInterface::LeaveInGameState()
{
    ASoundManager* sounds = ASoundManager::GetInstance();
    for (int i = 0; i < 4; i++)
    {
        if (sm_aiCrowdChannels[i] != -1)
        {
            sounds->StopSound(sm_aiCrowdChannels[i]);
            sm_aiCrowdChannels[i] = -1;
        }
    }
}

bool AVisitorInterface::ChooseUnitToDie(AUnit* killer)
{
    if (m_cState == 17 || m_cState == 6 || m_cState == 7)
    {
        return false;
    }
    ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(2));
    m_fTimeState = AParkManager::GetParkTime()->GetTotalParkTime();
    if (killer != 0)
    {
        Toshi::TVector3 position;
        Toshi::TVector3 direction;
        m_pSteer->GetPosition(position);
        killer->GetSteer().GetPosition(direction);
        direction.Subtract(position);
        direction.Normalise();
        m_pSteer->SetFacing(direction);
    }
    m_pSteer->SetSpeed(0.0f);
    m_pAnimatableObject->StopAllUserAnimations(false);
    m_pAnimatableObject->PlayAnimState(static_cast<OBJECT_ANIM_STATES>(33), 1.0f, 1.0f, -1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY,
        AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    SetMovement(false);
    if (m_pSteer->IsExactly(ACreatureSteer::m_sClass))
    {
        static_cast<ACreatureSteer*>(m_pSteer)->SetNoAvoidanceSteer(false);
    }
    return true;
}

void AVisitorInterface::UndoChooseUnitToDie()
{
    m_pAnimatableObject->StopAnimState(static_cast<OBJECT_ANIM_STATES>(33));
    SetMovement(true);
    if (m_pSteer->IsExactly(ACreatureSteer::m_sClass))
    {
        static_cast<ACreatureSteer*>(m_pSteer)->SetNoAvoidanceSteer(false);
    }
    ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(1));
    MakePanic(0);
}

void AVisitorInterface::OnParkEmergencyModeChange(bool emergency)
{
    if (emergency)
    {
        if (!IsInPanicState() && m_cState != 17 && m_cState != 2 && !IsOffRoad())
        {
            ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(11));
            if (GetCurrentlyInsideBuilding() == 0)
            {
                MakeEmergencyPanic();
            }
        }
    }
    else if (m_cState == 11)
    {
        StopPanic();
    }
}

void AVisitorInterface::OnParkClosingChange(bool closing)
{
    if (!closing)
    {
        if (m_cState == 16)
        {
            ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(0));
        }
    }
    else if (m_cState != 12 && m_cState != 13 && m_cState != 14 && m_cState != 15 && m_cState != 16 && m_cState != 18 && !IsInPanicState() &&
        m_cState != 17 && m_cState != 2 && !IsOffRoad())
    {
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(16));
    }
}

void AVisitorInterface::SetWaitToBeRescued(bool wait, bool force, bool addTarget)
{
    if (wait && ((force && m_cState != 5) || (!force && !(m_usFlags & 0x400))))
    {
        m_pSteer->Command_StandStill();
        if (m_pSteer->IsExactly(ACreatureSteer::m_sClass))
        {
            static_cast<ACreatureSteer*>(m_pSteer)->SetNoAvoidanceSteer(true);
        }
        m_pSteer->SetSpeed(0.0f);
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(5));
        m_usFlags |= 0x400;
        m_pAnimatableObject->ChangeMoveAnimationSet(sm_poWaitRescueAnims);
        if (addTarget)
        {
            AServiceTarget* target = new AServiceTarget(this, static_cast<AServiceTarget::TargetType>(9), g_8c56fc, 0);
            AParkManager::GetParkManager()->GetRangerControllerList()->AddServiceTarget(target);
        }
    }
    else if (!wait && (m_usFlags & 0x400))
    {
        BreakWaitRescue(true);
    }
}

void AVisitorInterface::MoveVisitorToTerrain(Toshi::TVector2& point, bool wander)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TVector3 position = point.GetVector3XZ();
    terrain->GetHeight(position);
    m_pSteer->SetPosition(position);
    SwitchToOffRoadSteering(true);
    m_pSteer->SetSpeed(0.0f);
    m_pAnimatableObject->StopAllUserAnimations(false);
    ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(4));
}

void AVisitorInterface::VisitorRejectsBuildingAttraction(AVisComponent& component)
{
    float satisfaction;
    float unused;
    AVisitorData::VisitorThoughts thought;
    CalculateBuildingRatings(component, unused, satisfaction, thought, m_cAttractionNum, false);
    BuildingAffectVisitorSat(satisfaction, 0.0f);
    UpdateStateThoughtIcon(thought);
    if (component.GetVisitorAttractionType(m_cAttractionNum) == 3)
    {
        m_ucIgnoreDinoTime = GetDinoAttractionStartLevel();
    }
}

void AVisitorInterface::VisitorAcceptsBuildingAttraction(AVisComponent& component, float amount)
{
    float satisfaction;
    float unused;
    AVisitorData::VisitorThoughts thought;
    CalculateBuildingRatings(component, unused, satisfaction, thought, m_cAttractionNum, false);
    BuildingAffectVisitorSat(satisfaction, amount);
    if (thought != 24)
    {
        UpdateStateThoughtIcon(thought);
    }
}

AVisitorInterface::SouvenirType AVisitorInterface::GetSouvenirType()
{
    SouvenirType types[3];
    int count = 0;
    if (m_usFlags & 0x80)
    {
        types[count++] = static_cast<SouvenirType>(2);
    }
    if (m_usFlags & 0x100)
    {
        types[count++] = static_cast<SouvenirType>(3);
    }
    if (m_usFlags & 0x40)
    {
        types[count++] = static_cast<SouvenirType>(1);
    }
    if (count > 0)
    {
        return types[g_oTheApp.GetRootTask()->GetRandom().GetInt(count)];
    }
    return static_cast<SouvenirType>(0);
}

void AVisitorInterface::BuySouvenirType(SouvenirType type, bool attach)
{
    switch (type)
    {
    case 1:
        m_usFlags |= 0x40;
        break;
    case 2:
        m_usFlags |= 0x80;
        break;
    case 3:
        m_usFlags |= 0x100;
        break;
    }
    if (attach)
    {
        AddSouvenirAttachment(type);
    }
}

bool AVisitorInterface::IsOrderAllowed_Rescue()
{
    AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
    ARangerControllerList* rangers = AParkManager::GetParkManager()->GetRangerControllerList();
    return rangers->m_iNumControllers > 0 && rangers->m_abHaveUpgrade[ARangerControllerList::UPGRADE_AUTO_PILOT] &&
           (m_cState == 4 || m_cState == 9 || m_cState == 10 || m_cState == 8) && features->IsFeatureAllowed(sm_pAutoRescueFeature);
}

bool AVisitorInterface::ExecuteOrder_DebugMakeHappy()
{
    StopPanic();
    m_afDrive[4] = 1.0f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    m_afDrive[5] = 1.0f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    m_afDrive[1] = 0.5f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    m_afDrive[2] = 0.5f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    m_afDrive[0] = 0.5f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    return true;
}

void AVisitorInterface::OnDestroy()
{
    if (m_pSteer->IsA(sm_rDinoSteerClass) && sm_iDinoSteeringCount > 0)
    {
        sm_iDinoSteeringCount--;
    }
    if (m_cState != 17)
    {
        int thought = m_cThought;
        if (m_cState != 0)
        {
            thought = m_cState + 38;
        }
        AParkManager::GetParkInfo()->VisitorLeavingPark(*this, thought);
    }
    AUnitManager::GetUnitManager()->GetUnitIcons()->RemoveIcon(this);
    AVisibleUnit::OnDestroy();
}

void AVisitorInterface::LoadTraits()
{
    if (!sm_bInitialisedTraits)
    {
        sm_bInitialisedTraits = true;
        const PProperties* traits = m_pTypeInfo->GetSubSection("Traits");
        int count = GetNumTraits();
        for (int i = 0; i < count; i++)
        {
            const char* name = AUnitTraits::GetTraitString(i);
            sm_afStaticTraits[i] = 0.0f;
            AUnitFactoryUnitType::GetUnitAttribute(sm_afStaticTraits[i], name, traits);
        }
    }
}

void AVisitorInterface::PlayVisitorSound(int sound)
{
    if (sound != -1)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(sound, m_pSteer->GetPosition(), 0, 1.0f);
    }
}

int AVisitorInterface::GetDinoAttractionStartLevel()
{
    int low = g_8c55bc;
    int high = g_8c55c0;
    return g_oTheApp.GetRootTask()->GetRandom().GetInt(low, high + 1);
}

void AVisitorInterface::RoadPointInvalidated(ARoadPoint* roadPoint)
{
    AUnit::RoadPointInvalidated(roadPoint);
    m_oBehaviour.RoadPointInvalidated(roadPoint);
}

void AVisitorInterface::VisitorVisitedDinoAttractionBuilding(AVisComponent& component)
{
    m_uiLastAttractionBuildingId = component.m_pOwner->m_pUnit->GetUID();
    m_ucIgnoreDinoTime = 0;
}

void AVisitorInterface::PlayWaitRescueWave()
{
    if (m_cState == 5)
    {
        static ANamedAnimation waveAnimation("noblnd_wave_lp");
        m_pAnimatableObject->PlayAnim(waveAnimation, false, false);
    }
}

void AVisitorInterface::ChangeThought(AVisitorData::VisitorThoughts thought)
{
    if (m_cThought != thought)
    {
        m_ucMsgStyle = static_cast<unsigned char>(g_oTheApp.GetRootTask()->GetRandom().GetInt(0, 0x1E));
        int oldThought = m_cThought;
        m_cThought = static_cast<signed char>(thought);
        if (m_cState)
        {
            oldThought = m_cState + 0x26;
        }
        int newThought = static_cast<signed char>(thought);
        if (m_cState)
        {
            newThought = m_cState + 0x26;
        }
        AParkManager::GetParkInfo()->VisitorChangedThought(oldThought, newThought, *this);
    }
    if (m_cThought == 0)
    {
        m_fTimeThought = 0.0f;
    }
    else
    {
        m_fTimeThought = AParkManager::GetParkTime()->GetTotalParkTime();
    }
}
