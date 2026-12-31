// AVisitorInterface: the needs of a visitor and what they make it do.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisitorInterface.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "AMoveAnimationSet.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"
#include "ASteer.h"
#include "AUnitIcons.h"
#include "AUnitManager.h"
#include "AVisComponent.h"
#include "PPropertyValue.h"
#include "TMath.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

extern float g_8c4a88;

extern float g_8c4a8c;

extern float g_8c4aa0;

extern float g_8c4aa4;

extern float g_8c4ab0;

extern float g_8c4ab8;

extern float g_8c4abc;

extern float g_8c4ac8;

extern float g_8c4ad8;

extern float g_8c4ae4;

extern float g_8c4b38;

extern float g_8c4b3c;

extern float g_8c4bb0;

extern float g_8c4bb8;

extern float g_8c4bbc;

extern float g_8c4bc0;

extern float g_8c4bd0;

extern float g_8c4be0;

extern float g_8c4bf4;

extern float g_8c4bf8;

extern float g_8c4c58;

extern float g_8c4c78;

extern float g_8c4c7c;

extern float g_8c4c80;

extern float g_8c4c84;

extern float g_8c4cb0;

extern float g_8c4e7c;

extern float g_8c4e80;

extern float g_8c5448;

extern float g_8c544c;

AVisitorInterface* __stdcall AVisitorInterface::SpawnNewVisitor(unsigned int cash, int type)
{
    unsigned char visitorType = (type >= 0) ? type : sm_poAllTypes->ChooseRandomVisitorType();
    Toshi::TPCString typeName = sm_poAllTypes->GetTypeInfo(visitorType).m_oTypeName;
    AVisitorInterface* visitor = static_cast<AVisitorInterface*>(AUnitManager::GetUnitManager()->CreateUnit(typeName, Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSX));
    visitor->Initialise(visitorType, cash);
    AParkManager::GetParkInfo()->VisitorEnteredPark(*visitor);
    return visitor;
}

void __stdcall AVisitorInterface::StaticUpdate(float deltaTime)
{
    if (sm_fOneSecondCount >= 1.0f)
    {
        sm_fOneSecondCount -= 1.0f;
    }
    sm_fOneSecondCount += deltaTime;
    if (sm_fDriveUpdateTime >= g_8c4bf4)
    {
        sm_fDriveUpdateTime -= g_8c4bf4;
    }
    sm_fDriveUpdateTime += deltaTime;
    sm_iUmbrellaUpCount = 0;
    if (sm_fUmbrellaTimeCount >= g_8c4bf8)
    {
        sm_fUmbrellaTimeCount -= g_8c4bf8;
    }
    sm_fUmbrellaTimeCount += deltaTime;
    sm_iCloseCrowdScore = 0;
    sm_iFarCrowdScore = 0;
}

void AVisitorInterface::StopPanic()
{
    switch (m_cState)
    {
    case 1:
    case 0xB:
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(0));
        break;
    case 8:
    {
        bool waitedForRescue = (m_usFlags & 0x400) != 0;
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(9));
        if (m_pSteer->IsA(sm_rDinoSteerClass))
        {
            if (!waitedForRescue && sm_iDinoSteeringCount <= sm_ciHighDinoSteeringCount && g_oTheApp.GetRootTask()->GetRandom().GetFloat() >= g_8c4cb0)
            {
                m_pSteer->Command_WanderPathfindingSpecific();
            }
            else
            {
                if (sm_iDinoSteeringCount > 0)
                {
                    sm_iDinoSteeringCount--;
                }
                SwitchSteeringClass(sm_rRoadSteerClass);
            }
        }
        if (waitedForRescue)
        {
            SetWaitToBeRescued(true, true, true);
        }
        break;
    }
    default:
        return;
    }
    if (m_pSteer->GetCurrentSteerInteraction())
    {
        m_pSteer->CancelSteerInteraction();
    }
    SetToWalkMode(static_cast<SetModeType>(1), GetAutoWalkSpeedModifier());
    if (m_afDrive[5] < 0.01f)
    {
        SetVisitorDrive(static_cast<VisitorDrive>(5), 0.01f, static_cast<AVisitorData::VisitorThoughts>(0));
    }
}

bool AVisitorInterface::GetIconType(unsigned int& icon, Toshi::TVector3& position, int& unknown1, int& unknown2, AUnitIconNode& node)
{
    if (m_ucIcon != 0 && !(m_usFlags & 1) && (AUnitIcons::GetShowInfoMode() || (m_usFlags & 0x200)))
    {
        icon = m_ucIcon;
        if (icon == 8 && m_afDrive[4] >= 0.5f)
        {
            icon = 7;
        }
        else if (icon == 5 && m_afDrive[4] <= 0.5f)
        {
            icon = 6;
        }
        position = m_pSteer->GetPosition();
        float progress = Toshi::TMath::Min((AParkManager::GetParkTime()->GetTotalParkTime() - m_fTimeIcon) / g_8c4bd0, 1.0f);
        position.y -= g_8c4e7c + (g_8c4e80 - g_8c4e7c) * progress;
        return true;
    }
    return false;
}

void AVisitorInterface::GetStats(AUnit::Statistic* statistics, float* values, unsigned int* flags, int numStats) const
{
    statistics[0] = static_cast<AUnit::Statistic>(6);
    values[0] = m_afDrive[4];
    if (m_afDrive[4] < g_8c4ad8)
    {
        flags[0] |= 1;
    }
    statistics[1] = static_cast<AUnit::Statistic>(7);
    values[1] = m_afDrive[2];
    if (m_afDrive[2] > g_8c4ab8)
    {
        flags[1] |= 1;
    }
    statistics[2] = static_cast<AUnit::Statistic>(4);
    values[2] = m_afDrive[1];
    if (m_afDrive[1] > g_8c4aa0)
    {
        flags[2] |= 1;
    }
    statistics[3] = static_cast<AUnit::Statistic>(2);
    values[3] = m_afDrive[0];
    if (m_afDrive[0] > g_8c4a88)
    {
        flags[3] |= 1;
    }
}

Toshi::TLString AVisitorInterface::GetVisitorComment() const
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    const AVisitorCommentData& comments = GetCommentDataForStateThought();
    return locale->Get(comments.m_iFirstComment + m_ucMsgStyle % comments.m_iNumComments);
}

float AVisitorInterface::GetVisitorSouvenirDesire()
{
    if (IsRainingAndNeedUmbrella())
    {
        return 1.0f;
    }
    if (GetSouvenirType() != 0)
    {
        return 0.0f;
    }
    float happiness = Toshi::TMath::Max(0.0f, (m_afDrive[4] - g_8c4c80) / (1.0f - g_8c4c80));
    float wealth = Toshi::TMath::Min(1.0f, m_uiCash / g_8c4c7c);
    return happiness * (wealth * g_8c4c84);
}

bool AVisitorInterface::IsAnyDriveVeryHigh() const
{
    return m_afDrive[0] > g_8c4a88 || m_afDrive[1] > g_8c4aa0 || m_afDrive[2] > g_8c4ab8;
}

void AVisitorInterface::VisitorSeenNewDinoEffect()
{
    if (m_afDrive[4] >= 0.5f)
    {
        ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
        int sound = sm_poAllTypes->GetTypeInfo(m_ucType).IsMale() ? 0xCB : 0xB6;
        soundManager->PlaySound3D(sound, m_pSteer->GetPosition(), 0, 1.0f);
    }
}

void AVisitorInterface::ApplyAestheticBoost(float boost)
{
    if (m_ucNumAestheticBoosts < 8)
    {
        m_ucNumAestheticBoosts++;
        ChangeVisitorDrive(static_cast<VisitorDrive>(4), boost * (1.0f / m_ucNumAestheticBoosts), static_cast<AVisitorData::VisitorThoughts>(0));
    }
}

// A visitor that has left the roads goes back to one near by, if there is one, and walks on, or runs when it is in a hurry
void AVisitorInterface::TryToFindRoad()
{
    if (m_cState == 7 || m_cState == 6)
    {
        return;
    }
    if (m_pSteer->GetCurrentSteerInteraction())
    {
        return;
    }
    ARoadNetwork* roadNetwork = ARoadNetwork::GetRoadNetwork();
    ARoadPoint* roadPoint = roadNetwork->GetClosestRoadPoint(m_pSteer->GetPosition(), 16.0f);
    if (!roadPoint)
    {
        return;
    }
    if (!m_pSteer->IsA(sm_rRoadSteerClass))
    {
        if (m_pSteer->IsA(sm_rDinoSteerClass))
        {
            if (sm_iDinoSteeringCount > 0)
            {
                sm_iDinoSteeringCount--;
            }
        }
        SwitchSteeringClass(sm_rRoadSteerClass);
    }
    else if (!m_pSteer->GetCurrentRoadPoint())
    {
        m_pSteer->Command_ConnectToRoadNetwork(*roadPoint);
    }
    if (GetVisitorFlag(static_cast<VisitorFlags>(4)) == true)
    {
        m_pAnimatableObject->StopAnimState(static_cast<OBJECT_ANIM_STATES>(4));
    }
    bool walk = true;
    if (m_cState == 8 || m_afDrive[5] < 0.05f)
    {
        walk = false;
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(1));
    }
    else if (m_cState == 10)
    {
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(0x12));
    }
    else
    {
        if (m_cState == 5)
        {
            AParkManager::GetParkManager()->GetRangerControllerList()->RemoveServiceTarget(this);
        }
        if (AParkManager::GetParkManager()->IsEmergencyMode())
        {
            walk = false;
            ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(0xb));
        }
        else
        {
            ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(0));
        }
    }
    if (walk)
    {
        SetToWalkMode(static_cast<SetModeType>(1), GetAutoWalkSpeedModifier());
    }
    else
    {
        SetToRunMode(static_cast<SetModeType>(1), GetAutoRunSpeedModifier());
    }
}

void AVisitorInterface::SnapToNearestRoad()
{
    if (m_pSteer->IsA(sm_rDinoSteerClass))
    {
        if (sm_iDinoSteeringCount > 0)
        {
            sm_iDinoSteeringCount--;
        }
        SwitchSteeringClass(sm_rRoadSteerClass);
    }
    if (!m_pSteer->IsA(sm_rRoadSteerClass))
    {
        return;
    }
    if (!m_pSteer->GetCurrentRoadPoint())
    {
        ARoadNetwork* roadNetwork = ARoadNetwork::GetRoadNetwork();
        ARoadPoint* roadPoint = roadNetwork->GetClosestRoadPoint(m_pSteer->GetPosition(), 80.0f);
        if (roadPoint)
        {
            Toshi::TVector3 position(roadPoint->GetPosition().m_sX, 0.0f, roadPoint->GetPosition().m_sY);
            AParkManager::GetTerrain()->SafeGetHeight(position);
            m_pSteer->SetPosition(position);
            m_pSteer->Command_ConnectToRoadNetwork(*roadPoint);
        }
        if (IsOffRoad())
        {
            ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(0));
        }
    }
}

float AVisitorInterface::ConsiderBuildingAttraction(AVisComponent& component)
{
    float bestRating = -1.0f;
    int bestAttraction = 0;
    int numAttractions = component.GetNumAttractionTypes();
    for (int i = 0; i < numAttractions; i++)
    {
        float rating;
        float satisfaction;
        AVisitorData::VisitorThoughts thought;
        CalculateBuildingRatings(component, rating, satisfaction, thought, i, true);
        if (rating > bestRating)
        {
            bestRating = rating;
            bestAttraction = i;
        }
    }
    m_cAttractionNum = bestAttraction;
    return bestRating;
}

float AVisitorInterface::VisitorAcceptsDriveBuildingAttraction(AVisComponent& component, VisitorDrive drive, float scale)
{
    float rating;
    float value;
    AVisitorData::VisitorThoughts thought;
    CalculateBuildingRatings(component, rating, value, thought, m_cAttractionNum, false);
    float need = m_afDrive[drive];
    float satisfaction = BuildingAffectVisitorSat(value, (need * g_8c4b38 + component.GetServiceQuality() * g_8c4b3c) * scale);
    if (satisfaction > (g_8c4b3c + g_8c4b38) / 2.0f)
    {
        thought = static_cast<AVisitorData::VisitorThoughts>(0x16);
    }
    else if (thought == 0x18)
    {
        thought = static_cast<AVisitorData::VisitorThoughts>(0);
    }
    m_afDrive[drive] = 0.0f;
    UpdateStateThoughtIcon(thought);
    if (drive == 0)
    {
        ChangeVisitorDrive(static_cast<VisitorDrive>(1), need * g_8c4ab0, thought);
    }
    return satisfaction;
}

float AVisitorInterface::GetShortTimeInParkModifier()
{
    float timeInPark = AParkManager::GetParkTime()->GetTotalParkTime() - m_fEntryTime;
    if (timeInPark > g_8c4be0 * 2.0f)
    {
        return 1.0f;
    }
    if (timeInPark < g_8c4be0)
    {
        return 0.0f;
    }
    return (timeInPark - g_8c4be0) / g_8c4be0;
}

void AVisitorInterface::GetVisitorType(PPropertyValue& value)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    int typeNames[4] = { 0x30C1, 0x30C2, 0x30C3, 0x30C0 };
    value = locale->Get(typeNames[sm_poAllTypes->GetTypeInfo(m_ucType).m_eExperienceType]);
}

void AVisitorInterface::UnitHasExitedBuilding(AUnit& building, AUnit::LeaveBuildingReason reason)
{
    AUnit::UnitHasExitedBuilding(building, reason);
    switch (m_cState)
    {
    case 1:
        MakePanic(0);
        break;
    case 0xB:
        MakeEmergencyPanic();
        break;
    default:
        if (m_ucNumAestheticBoosts > 0 && g_oTheApp.GetRootTask()->GetRandom().GetFloat() < g_8c4c78)
        {
            m_ucNumAestheticBoosts--;
        }
        break;
    }
}

float __stdcall AVisitorInterface::GetCrowdNoiseScore()
{
    float farScore = sm_iFarCrowdScore;
    float score = (farScore * g_8c5448 + sm_iCloseCrowdScore) / g_8c544c;
    if (score > 1.0f)
    {
        score = 1.0f;
    }
    return score;
}

float AVisitorInterface::GetAutoWalkSpeedModifier()
{
    float modifier = 1.0f;
    switch (m_cState)
    {
    case 0xA:
        modifier = g_8c4bbc;
        break;
    case 0x12:
        modifier = g_8c4bc0;
        break;
    default:
        if (IsOffRoad())
        {
            modifier = g_8c4bb8;
        }
        break;
    }
    return modifier * (1.0f + g_oTheApp.GetRootTask()->GetRandom().GetFloat2() * g_8c4bb0);
}

float AVisitorInterface::GetAutoRunSpeedModifier()
{
    float modifier = 1.0f;
    if (IsOffRoad())
    {
        modifier = (m_cState == 0xA) ? g_8c4bbc : g_8c4bb8;
    }
    return modifier * (1.0f + g_oTheApp.GetRootTask()->GetRandom().GetFloat2() * g_8c4bb0);
}

void AVisitorInterface::ChangeVisitorState(AVisitorData::VisitorStates state)
{
    if (m_cState != state)
    {
        if (m_usFlags & 0x400)
        {
            switch (state)
            {
            case 4:
            case 5:
            case 6:
            case 7:
                break;
            case 8:
            case 9:
            case 0xA:
                BreakWaitRescue(false);
                break;
            default:
                BreakWaitRescue(true);
                break;
            }
        }
        int oldIndex = m_cThought;
        if (m_cState != 0)
        {
            oldIndex = m_cState + 0x26;
        }
        m_cState = state;
        m_ucMsgStyle = g_oTheApp.GetRootTask()->GetRandom().GetInt(0, 30);
        if (m_cState != 0)
        {
            m_cThought = 0;
            m_fTimeThought = AParkManager::GetParkTime()->GetTotalParkTime();
        }
        int newIndex = m_cThought;
        if (m_cState != 0)
        {
            newIndex = m_cState + 0x26;
        }
        AParkManager::GetParkInfo()->VisitorChangedThought(oldIndex, newIndex, *this);
        m_fTimeState = AParkManager::GetParkTime()->GetTotalParkTime();
        m_ucStateCount = 0;
        UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
        PlayVisitorSound(sm_poAllTypes->GetTypeInfo(m_ucType).IsMale() ? ms_aStateComments[m_cState].m_iMaleSound : ms_aStateComments[m_cState].m_iFemaleSound);
    }
}

AVisitorData::VisitorThoughts AVisitorInterface::GetDriveStateThought(AVisitorData::VisitorThoughts thought)
{
    if (m_afDrive[4] >= g_8c4ae4)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(5));
    }
    if (m_afDrive[4] <= g_8c4ad8)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(8));
    }
    if (m_afDrive[5] <= g_8c4ac8)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(9));
    }
    if (m_afDrive[0] >= g_8c4a8c)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(1));
    }
    if (m_afDrive[1] >= g_8c4aa4)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(2));
    }
    if (m_afDrive[2] >= g_8c4abc)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(3));
    }
    if (m_afDrive[3] >= 0.85f)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(4));
    }
    if (m_afDrive[4] >= 0.8f)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(6));
    }
    if (m_afDrive[4] <= 0.2f)
    {
        thought = GetPriorityThought(thought, static_cast<AVisitorData::VisitorThoughts>(7));
    }
    return thought;
}

Toshi::TLString AVisitorInterface::Imp_GetScreenName() const
{
    return sm_poAllTypes->GetFirstVisitorName(m_oName, sm_poAllTypes->GetTypeInfo(m_ucType).IsMale());
}

void AVisitorInterface::GetVisitorCommentAux(PPropertyValue& value)
{
    value = GetVisitorComment();
}

void AVisitorInterface::ApplyATMEffect()
{
    m_uiCash = static_cast<unsigned int>(g_8c4c58 * m_uiCash);
}
