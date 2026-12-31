// AVisitorInterface: saving and loading.
#include "AVisitorInterface.h"
#include "AAnimatableObject.h"
#include "AAnimationRef.h"
#include "ADebugProfile.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "ASteer.h"
#include "ASaveData.h"

bool AVisitorInterface::Serialise(ASaveData& data)
{
    SerialiseSteeringObject(data);
    data.PutValue("VisitorDrives", m_afDrive, 6);
    data.PutValue("VisitorEntryFee", m_uiEntryFee);
    data.PutValue("WanderRandomCount", m_ucWanderRandomCount);
    data.PutValue("Flags", m_usFlags);
    data.PutValue("EntryTime", m_fEntryTime);
    data.PutValue("Cash", m_uiCash);
    data.PutValue("ExpectedFee", m_uiExpectedPayment);
    data.PutValue("VisitorType", m_ucType);
    data.PutValue("ExperienceModifierIndex", m_ucExperienceModifierIndex);
    data.PutValue("MsgStyle", m_ucMsgStyle);
    data.PutValue("DinoCheckCount", m_fDinoCheckCount);
    data.PutValue("CurrentThought", static_cast<unsigned char>(m_cThought));
    data.PutValue("CurrentIcon", static_cast<unsigned char>(m_ucIcon));
    data.PutValue("CurrentState", static_cast<unsigned char>(m_cState));
    data.PutValue("TimeThought", m_fTimeThought);
    data.PutValue("TimeIcon", m_fTimeIcon);
    data.PutValue("TimeState", m_fTimeState);
    data.PutValue("StateCount", m_ucStateCount);
    data.PutValue("FirstNameIndex", m_oName.m_ucFirstNameIndex);
    data.PutValue("LastNameIndex", m_oName.m_ucLastNameIndex);
    data.PutValue("LocationIndex", m_oName.m_ucLocationIndex);
    data.PutValue("AttractionNum", m_cAttractionNum);
    data.PutValue("NumAestheticBoosts", m_ucNumAestheticBoosts);
    data.PutValue("SteerInteractionCheckTime", m_fUnkC8);
    m_oDinoExperience.Serialise(data);
    data.PutValue("IgnoreDinoTime", m_ucIgnoreDinoTime);
    data.PutValue("LastAttractionBuildingId", m_uiLastAttractionBuildingId);
    return true;
}

bool AVisitorInterface::Deserialise(ASaveData& data)
{
    // What is left of the timing of this function; the names are guesses.
    static ADebugProfile s_oProfile;
    static bool s_bStart;
    static int s_iCount;
    if (s_bStart)
    {
        s_bStart = false;
    }

    Initialise(0, 0);
    DeserialiseSteeringObject(data);
    if (m_pSteer->IsA(sm_rDinoSteerClass))
    {
        sm_iDinoSteeringCount++;
    }
    data.GetValue("VisitorDrives", m_afDrive, 6);
    data.GetValue("VisitorEntryFee", m_uiEntryFee);
    data.GetValue("WanderRandomCount", m_ucWanderRandomCount);
    data.GetValue("Flags", m_usFlags);
    m_usFlags &= ~0x2000;
    data.GetValue("EntryTime", m_fEntryTime);
    data.GetValue("Cash", m_uiCash);
    data.GetValue("ExpectedFee", m_uiExpectedPayment);
    data.GetValue("VisitorType", m_ucType);
    data.GetValue("ExperienceModifierIndex", m_ucExperienceModifierIndex);
    data.GetValue("MsgStyle", m_ucMsgStyle);
    data.GetValue("DinoCheckCount", m_fDinoCheckCount);
    unsigned char value;
    data.GetValue("CurrentThought", value);
    m_cThought = value;
    data.GetValue("CurrentIcon", value);
    m_ucIcon = value;
    data.GetValue("CurrentState", value);
    m_cState = value;
    data.GetValue("TimeThought", m_fTimeThought);
    data.GetValue("TimeIcon", m_fTimeIcon);
    data.GetValue("TimeState", m_fTimeState);
    data.GetValue("StateCount", m_ucStateCount);
    data.GetValue("FirstNameIndex", m_oName.m_ucFirstNameIndex);
    data.GetValue("LastNameIndex", m_oName.m_ucLastNameIndex);
    data.GetValue("LocationIndex", m_oName.m_ucLocationIndex, m_oName.m_ucLocationIndex);
    data.GetValue("AttractionNum", m_cAttractionNum, 0);
    data.GetValue("NumAestheticBoosts", m_ucNumAestheticBoosts, 0);
    data.GetValue("SteerInteractionCheckTime", m_fUnkC8, 0.0f);
    m_oDinoExperience.Deserialise(data);
    if (data.GetClassVersionMajor(m_sClass) >= 3)
    {
        data.GetValue("IgnoreDinoTime", m_ucIgnoreDinoTime);
        data.GetValue("LastAttractionBuildingId", m_uiLastAttractionBuildingId);
    }
    if (m_cState != 17)
    {
        if (IsInPanicState())
        {
            SetToRunMode(static_cast<SetModeType>(2), GetAutoRunSpeedModifier());
        }
        else
        {
            SetToWalkMode(static_cast<SetModeType>(2), GetAutoWalkSpeedModifier());
        }
        if (m_cState == 9 || m_cState == 10 || m_cState == 8)
        {
            m_pSteer->Command_WanderPathfindingSpecific();
        }
    }
    if (m_cState != 17)
    {
        AParkManager::GetParkInfo()->VisitorEnteredPark(*this);
        int oldThought = ConvertStateThoughtToIndex(static_cast<AVisitorData::VisitorStates>(0), static_cast<AVisitorData::VisitorThoughts>(0));
        int newThought = ConvertStateThoughtToIndex(static_cast<AVisitorData::VisitorStates>(m_cState), static_cast<AVisitorData::VisitorThoughts>(m_cThought));
        AParkManager::GetParkInfo()->VisitorChangedThought(oldThought, newThought, *this);
    }
    else
    {
        // knocked over: the visitor stays in the last pose of the animation
        m_pAnimatableObject->SetAutoMovementBlending(false);
        OBJECT_ANIM_STATES state = static_cast<OBJECT_ANIM_STATES>(sm_oHitBackAnim.m_iState);
        const char* name = sm_oHitBackAnim.m_oName;
        AAnimationRef* animation = const_cast<AAnimationRef*>(m_pAnimatableObject->PlayAnimExplicit(
            state, name, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP,
            AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION,
            AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END));
        if (animation)
        {
            m_pAnimatableObject->SetAnimParamsDirect(animation, 1.0f, 1.0f, m_pAnimatableObject->GetAnimLength(animation));
            m_pAnimatableObject->SetLockLastPose(state, name, true);
        }
    }
    if (s_iCount++ == 5)
    {
        s_iCount = 0;
    }
    return true;
}
