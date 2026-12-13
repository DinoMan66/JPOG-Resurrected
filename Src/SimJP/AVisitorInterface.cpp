// AVisitorInterface: behaviour and state of a park visitor.
#include "AVisitorInterface.h"
#include "AWeatherManager.h"
#include "PPropertyValue.h"

extern AWeatherManager* g_8500a0;
extern float g_8c4c88;

extern float g_8c4c8c;

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisitorInterface)

AAccessorTable* AVisitorInterface::GetAccessorTable()
{
    return &ms_oAccessorTable;
}

AAccessorTable* __stdcall AVisitorInterface::StaticGetAccessorTable()
{
    return &ms_oAccessorTable;
}

void AVisitorInterface::SetCash(unsigned int cash)
{
    m_uiCash = cash;
}

bool AVisitorInterface::IsSerialiseable()
{
    return true;
}

bool AVisitorInterface::DoesVisitorWantToLeavePark()
{
    if (m_cState == 12 || m_cState == 13 || m_cState == 14 || m_cState == 15 || m_cState == 16 || m_cState == 18)
    {
        return true;
    }
    return false;
}

void AVisitorInterface::SetVisitorFlag(VisitorFlags flag, bool set)
{
    if (set != true)
    {
        m_usFlags &= ~flag;
    }
    else
    {
        m_usFlags |= flag;
    }
}

bool AVisitorInterface::GetVisitorFlag(VisitorFlags flag) const
{
    return (flag & m_usFlags) != 0;
}

int AVisitorInterface::GetNumTraits() const
{
    return 0x13;
}

bool AVisitorInterface::IsWanderingRandomly() const
{
    return (m_usFlags & 0x2) != 0;
}

void AVisitorInterface::DecrementDinoInterest()
{
    if (m_ucDinoInterest > 0)
    {
        m_ucDinoInterest--;
    }
}

void AVisitorInterface::IncrementDinoInterest()
{
    m_ucDinoInterest++;
}

void AVisitorInterface::SpendCash(int amount)
{
    if (m_uiCash < static_cast<unsigned int>(amount))
    {
        m_uiCash = 0;
    }
    else
    {
        m_uiCash -= amount;
    }
}

unsigned int AVisitorInterface::GetExpectedPayment()
{
    return m_uiExpectedPayment;
}

void AVisitorInterface::SetExpectedPayment(unsigned int payment)
{
    m_uiExpectedPayment = payment;
}

float AVisitorInterface::GetVisitorDrive(VisitorDrive drive) const
{
    return m_afDrive[drive];
}

AEQualities* AVisitorInterface::GetDinoExperienceQualities()
{
    return &m_oDinoExperience;
}

unsigned int AVisitorInterface::GetVisitorEntryFee() const
{
    return m_uiEntryFee;
}

unsigned short AVisitorInterface::GetFlags() const
{
    return m_usFlags;
}

unsigned int AVisitorInterface::GetCash() const
{
    return m_uiCash;
}

AVisitorData::VisitorStates AVisitorInterface::GetCurrentState() const
{
    return static_cast<AVisitorData::VisitorStates>(m_cState);
}

unsigned int AVisitorInterface::GetCurrentIcon() const
{
    return m_ucIcon;
}

AVisitorData::VisitorThoughts AVisitorInterface::GetCurrentThought() const
{
    return static_cast<AVisitorData::VisitorThoughts>(m_cThought);
}

bool AVisitorInterface::IsInPanicState()
{
    if (m_cState == 1 || m_cState == 8 || m_cState == 11)
    {
        return true;
    }
    return false;
}

bool AVisitorInterface::IsOffRoad()
{
    if (m_cState == 4 || m_cState == 9 || m_cState == 5 || m_cState == 6 || m_cState == 7 || m_cState == 10 || m_cState == 8)
    {
        return true;
    }
    return false;
}

bool AVisitorInterface::IsUnitDead() const
{
    return m_cState == 17;
}

bool AVisitorInterface::IsUnitAttached() const
{
    return (m_usFlags & 0x2000) != 0;
}

bool AVisitorInterface::IsUnitWaitingToDie() const
{
    return m_cState == 2;
}

bool AVisitorInterface::HasBeenRescued()
{
    return m_cState == 7;
}

bool AVisitorInterface::SetRescued()
{
    ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(7));
    return true;
}

bool AVisitorInterface::IsBeingRescued()
{
    return m_cState == 6;
}

bool AVisitorInterface::IsWaitingToBeRescued()
{
    return m_cState == 5;
}

void AVisitorInterface::ForceLeavePark()
{
    if (m_cState != 17 && m_cState != 12 && m_cState != 13 && m_cState != 14 && m_cState != 15 && m_cState != 16 && m_cState != 18)
    {
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(12));
    }
}

bool AVisitorInterface::ShowDetailsIfInfoState()
{
    return true;
}

bool AVisitorInterface::IsVisitorMale() const
{
    return (ms_pVisitorAllTypes->GetTypeInfo(m_ucType).m_ucFlags & 0x1) != 0;
}

AVisitorTypeInfo& AVisitorInterface::GetVisitorTypeInfo()
{
    return ms_pVisitorAllTypes->GetTypeInfo(m_ucType);
}

const AExperienceModifiers* AVisitorInterface::GetDinoExperienceModifiers() const
{
    return ms_pVisitorAllTypes->GetExperienceModifiersForType(m_ucType);
}

bool AVisitorInterface::HasAttachment()
{
    return m_pVisitorAnim->m_iAttachment != 0;
}

bool AVisitorInterface::DoesHaveUmbrella()
{
    return (m_usFlags & 0x20) != 0;
}

float AVisitorInterface::GetTrait(unsigned int trait) const
{
    return ms_afTraits[trait];
}

void AVisitorInterface::SetTrait(unsigned int trait, float value)
{
}

bool AVisitorInterface::IsOrderAllowed_DebugIncreaseDrives()
{
    return true;
}

bool AVisitorInterface::IsOrderAllowed_DebugMakeSad()
{
    return true;
}

bool AVisitorInterface::IsOrderAllowed_DebugMakeHappy()
{
    return true;
}

bool AVisitorInterface::IsOrderAllowed_DebugKill()
{
    return true;
}

bool AVisitorInterface::IsOrderAllowed_DebugScare()
{
    return true;
}

bool AVisitorInterface::IsOrderAllowed_DinoCard()
{
    return true;
}

bool AVisitorInterface::IsOrderAllowed_Passport()
{
    return true;
}

bool AVisitorInterface::IsOrderAllowed_Guestbook()
{
    return true;
}

bool AVisitorInterface::ExecuteOrder_DinoCard()
{
    return true;
}

void AVisitorInterface::DebugPrintStats()
{
}

void AVisitorInterface::SetVisitorAnimBreakpoints()
{
}

void AVisitorInterface::GetSceneGraphType(bool& isAnimated, int& type)
{
    isAnimated = true;
    type = 0;
}

bool __stdcall AVisitorInterface::MatchIsLiveVisitor(AUnit* unit)
{
    if ((unit->GetUnitFlags() & AUnit::UNITFLAG_VISITOR) == 0)
    {
        return false;
    }
    if (!unit->IsUnitDead())
    {
        return true;
    }
    return false;
}

bool __stdcall AVisitorInterface::MatchIsVisitor(AUnit* unit)
{
    if ((unit->GetUnitFlags() & AUnit::UNITFLAG_VISITOR) != 0)
    {
        return true;
    }
    return false;
}

float __stdcall AVisitorInterface::GetGuestbookWeightForIndex(int index)
{
    if (index < 0x26)
    {
        return ms_aThoughtComments[index].m_fWeight;
    }
    return ms_aStateComments[index - 0x26].m_fWeight;
}

const AVisitorCommentData& __stdcall AVisitorInterface::GetCommentDataForIndex(int index)
{
    if (index < 0x26)
    {
        return ms_aThoughtComments[index];
    }
    return ms_aStateComments[index - 0x26];
}

void __stdcall AVisitorInterface::ConvertIndexToStateThought(int index, AVisitorData::VisitorStates& state, AVisitorData::VisitorThoughts& thought)
{
    if (index < 0x26)
    {
        state = static_cast<AVisitorData::VisitorStates>(0);
        thought = static_cast<AVisitorData::VisitorThoughts>(index);
    }
    else
    {
        state = static_cast<AVisitorData::VisitorStates>(index - 0x26);
        thought = static_cast<AVisitorData::VisitorThoughts>(0);
    }
}

int __stdcall AVisitorInterface::ConvertStateThoughtToIndex(AVisitorData::VisitorStates state, AVisitorData::VisitorThoughts thought)
{
    if (state != 0)
    {
        return state + 0x26;
    }
    return thought;
}

AVisitorAllTypes* __stdcall AVisitorInterface::GetVisitorAllTypes()
{
    return ms_pVisitorAllTypes;
}

void AVisitorInterface::GetVisitorStatusUmbrella(PPropertyValue& value)
{
    value.SetBoolean((m_usFlags & 0x20) != 0);
}

void AVisitorInterface::GetVisitorStatusSouvenir(PPropertyValue& value)
{
    value.SetBoolean(GetSouvenirType() != 0);
}

void AVisitorInterface::GetVisitorStatusRescue(PPropertyValue& value)
{
    value = (m_usFlags & 0x400) != 0;
}

void AVisitorInterface::GetVisitorSecurity(PPropertyValue& value)
{
    value = m_afDrive[5];
}

void AVisitorInterface::GetNumDinoSpeciesSeen(PPropertyValue& value)
{
    value = m_oDinoExperience.GetNumDinoSpeciesSeen();
}

void AVisitorInterface::GetVisitorMoney(PPropertyValue& value)
{
    value = static_cast<int>(m_uiCash);
}

float AVisitorInterface::GetVisitorDriveThresholded(VisitorDrive drive, float threshold) const
{
    if (m_afDrive[drive] >= threshold)
    {
        return m_afDrive[drive];
    }
    return 0.0f;
}

void AVisitorInterface::PostDeserialiseLink()
{
    AVisibleUnit::PostDeserialiseLink();
}

void AVisitorInterface::UnitExitPark()
{
    AUnit::UnitExitPark();
}

Toshi::TClass& AVisitorInterface::GetSteerClass() const
{
    return const_cast<Toshi::TClass&>(sm_rRoadSteerClass);
}

AVisitorData& AVisitorData::operator=(AVisitorData const&)
{
    return *this;
}

bool AVisitorTypeInfo::IsMale() const
{
    return GetFlagConstant((FlagConstants)1);
}

bool AVisitorTypeInfo::IsVip() const
{
    return GetFlagConstant((FlagConstants)2);
}

bool AVisitorTypeInfo::IsSpecial() const
{
    return GetFlagConstant((FlagConstants)4);
}

bool AEQualities::HaveSeenDinoType(int type) const
{
    return (m_uiDinoSeenMask & (1 << type)) != 0;
}

void AEQualities::UpdateDinoTypeAsSeen(int type)
{
    m_uiDinoSeenMask |= 1 << type;
}

bool AVisitorInterface::CanBeRescued()
{
    if (!GetCurrentlyInsideBuilding() && m_cState != 6 && m_cState != 7 && m_cState != 2 && m_cState != 17)
        return true;
    return false;
}

bool AVisitorInterface::IsRainingAndNeedUmbrella()
{
    if (m_usFlags & 0x20)
        return false;
    int weather = g_8500a0->m_eCurrentWeather;
    if (weather == 1 || weather == 2)
        return true;
    return false;
}

bool AVisitorInterface::CanCheckForSteerInteraction()
{
    if (m_fUnkC8 > g_8c4c88)
    {
        if (!m_cState)
            return true;
    }
    return false;
}

bool AVisitorInterface::DoesVisitorWantSafety()
{
    return IsInPanicState();
}

bool AVisitorInterface::HasUmbrellaAttachment()
{
    return GetCurrentAttachmentType() <= 3;
}

const Toshi::TPCString& AVisitorTypeInfo::GetTypeName() const
{
    return m_oTypeName;
}

bool AVisitorInterface::ExecuteOrder_DebugMakeSad()
{
    m_afDrive[4] = 0.0f;
    UpdateStateThoughtIcon(static_cast<AVisitorData::VisitorThoughts>(0));
    return true;
}

AEQualities::ExpQualityComments AEQualities::GetCommentForDinoExp(const AExperienceModifiers& modifiers) const
{
    ExpQualityComments comment;
    CalculateDinosaurExperience(modifiers, comment);
    return comment;
}

void AVisitorInterface::HaveAssignedSteerInteraction()
{
    m_fUnkC8 = -g_8c4c8c;
}

void AVisitorInterface::SetDontRenderIcons(bool dontRender)
{
    if (dontRender)
        m_usFlags |= 1;
    else
        m_usFlags &= ~1;
}
