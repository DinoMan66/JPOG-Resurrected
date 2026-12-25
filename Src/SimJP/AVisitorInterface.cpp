// AVisitorInterface: behaviour and state of a park visitor.
#define TOSHI_STRING_ASSIGN_NOT_INLINED   // MATCHING_NOTES #21
#define AVISITORTYPEINFO_FLAGS_NOT_INLINED
#include "AVisitorInterface.h"
#include "AAccessorTable.h"
#include "AAttachmentObject.h"
#include "AMoveAnimationSet.h"
#include "AUnitOrders.h"
#include "TSystem.h"
#include "TMath.h"
#include "TNewDelete.h"
#include "AWeatherManager.h"
#include "PPropertyValue.h"
#include "AParkManager.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AModalDialogState.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "ARootState.h"
#include "ADialogClasses.h"
#include "AUnitInfoState.h"

extern AWeatherManager* g_8500a0;
extern float g_8c4c88;

extern float g_8c4c8c;

TOSHI_DEFINE_CLASS_CREATE(AVisitorInterface)

void __stdcall AVisitorInterface::InitialiseStatic()
{
    ms_oAccessorTable.Initialise(&AUnit::ms_oAccessorTable);
    ms_oAccessorTable.AddAccessor("VisitorName",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorNameAux));
    ms_oAccessorTable.AddAccessor("VisitorType",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorType));
    ms_oAccessorTable.AddAccessor("VisitorMoney",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorMoney));
    ms_oAccessorTable.AddAccessor("VisitorComment",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorCommentAux));
    ms_oAccessorTable.AddAccessor("VisitorDinoSpeciesSeen",
        static_cast<AAccessor::GetFunction>(static_cast<void (AVisitorInterface::*)(PPropertyValue&)>(&AVisitorInterface::GetNumDinoSpeciesSeen)));
    ms_oAccessorTable.AddAccessor("VisitorSecurity",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorSecurity));
    ms_oAccessorTable.AddAccessor("VisitorDinoExp",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorDinoExp));
    ms_oAccessorTable.AddAccessor("VisitorUmbrella",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorStatusUmbrella));
    ms_oAccessorTable.AddAccessor("VisitorSouvenir",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorStatusSouvenir));
    ms_oAccessorTable.AddAccessor("VisitorRescue",
        static_cast<AAccessor::GetFunction>(&AVisitorInterface::GetVisitorStatusRescue));

    sm_poAllTypes = new AVisitorAllTypes;
    sm_poAllTypes->CreateIfNeeded();
    sm_poWaitRescueAnims = new AMoveAnimationSet(true);
    sm_poWaitRescueAnims->m_sIdle = "lkup_lp";
    sm_pAutoRescueFeature = Toshi::TSystem::GetCStringPool()->Get("AutoRescue");
    StaticGetOrders();
}

void __stdcall AVisitorInterface::DeinitialiseStatic()
{
    delete sm_poAllTypes;
    sm_poAllTypes = 0;
    delete sm_poWaitRescueAnims;
    sm_poWaitRescueAnims = 0;
}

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

void AVisitorInterface::SetHasUmbrella(bool hasUmbrella)
{
    if (!hasUmbrella)
    {
        m_usFlags &= ~0x20;
    }
    else
    {
        m_usFlags |= 0x20;
    }
}

void AVisitorInterface::SetUnitIsAttached(bool attached)
{
    SetVisitorFlag(static_cast<VisitorFlags>(0x2000), attached);
}

bool AVisitorInterface::GetVisitorFlag(VisitorFlags flag) const
{
    return (m_usFlags & flag) != 0;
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
    if (m_uiCash >= static_cast<unsigned int>(amount))
    {
        m_uiCash -= amount;
    }
    else
    {
        m_uiCash = 0;
    }
}

unsigned int AVisitorInterface::GetExpectedPayment()
{
    return m_uiExpectedPayment;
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
    return (sm_poAllTypes->GetTypeInfo(m_ucType).m_ucFlags & 0x1) != 0;
}

AVisitorTypeInfo& AVisitorInterface::GetVisitorTypeInfo()
{
    return sm_poAllTypes->GetTypeInfo(m_ucType);
}

const AExperienceModifiers* AVisitorInterface::GetDinoExperienceModifiers() const
{
    return sm_poAllTypes->GetExperienceModifiersForType(m_ucType);
}

bool AVisitorInterface::HasAttachment()
{
    return m_pAttachment->GetState() != 0;
}

float AVisitorInterface::GetTrait(unsigned int trait) const
{
    return sm_afStaticTraits[trait];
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
        return false;
    return !unit->IsUnitDead() ? true : false;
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
        return ms_aThoughtComments[index].m_oComments;
    }
    index -= 0x26;
    return ms_aStateComments[index].m_oComments;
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
    int index = thought;
    if (state != 0)
    {
        index = state + 0x26;
    }
    return index;
}

AVisitorAllTypes* __stdcall AVisitorInterface::GetVisitorAllTypes()
{
    return sm_poAllTypes;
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
    if (m_afDrive[drive] < threshold)
    {
        return 0.0f;
    }
    return m_afDrive[drive];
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

int AEQualities::GetNumDinoSpeciesSeen() const
{
    int count = 0;
    int numTypes = AParkManager::GetDNAManager()->GetDinoList()->GetNumDinoTypes();
    for (int type = 0; type < numTypes; type++)
    {
        if (m_uiDinoSeenMask & (1 << type))
        {
            count++;
        }
    }
    return count;
}

bool AVisitorInterface::CanBeRescued()
{
    return !IsUnitInBuilding() && m_cState != 6 && m_cState != 7 && m_cState != 2 && m_cState != 17;
}

bool AVisitorInterface::IsRainingAndNeedUmbrella()
{
    return !DoesHaveUmbrella() && g_8500a0->IsRaining();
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

// Puts the carried object away when the visitor walks into a building.
void AVisitorInterface::UnitHasEnteredBuilding(AUnit& building)
{
    if (HasAttachment() && m_pAttachment->IsShown())
        RemoveAttachment(1);
}

// Tuning values the visitor code compares with; their names are not known
extern int g_8c5588;    // the most the wander count can reach
extern int g_8c558c;    // wander count at or above which the wander flag (bit 1) is set
extern int g_8c5590;    // wander count at or below which the wander flag (bit 1) is cleared
extern int g_8c55b0;    // m_ucIgnoreDinoTime below this ignores the dinosaur attractions

void AVisitorInterface::DecrementWanderRandomCount()
{
    if (m_ucWanderRandomCount > 0)
    {
        m_ucWanderRandomCount--;
        if (m_ucWanderRandomCount <= g_8c5590)
        {
            m_usFlags &= ~2;
        }
    }
}

bool AVisitorInterface::IsIgnoringDinoAttractions() const
{
    if (m_ucIgnoreDinoTime < g_8c55b0)
    {
        return true;
    }
    if (IsAnyDriveVeryHigh())
    {
        return true;
    }
    return false;
}

// Souvenir types 1 to 3 are carried as attachments 4 to 6
void AVisitorInterface::AddSouvenirAttachment(SouvenirType type)
{
    int attachment = 0;
    switch (type)
    {
    case 1:
        attachment = 4;
        break;
    case 2:
        attachment = 5;
        break;
    case 3:
        attachment = 6;
        break;
    }
    AddAttachment(attachment, 0);
}

void AVisitorInterface::AddUmbrellaAttachment()
{
    AddAttachment(sm_poAllTypes->GetTypeInfo(m_ucType).m_eExperienceType, 0);
}

bool AVisitorInterface::ExecuteOrder_Rescue()
{
    if (IsOrderAllowed_Rescue())
    {
        SetWaitToBeRescued(true, true, true);
    }
    return true;
}

bool AVisitorInterface::ExecuteOrder_DebugKill()
{
    if (GetCurrentlyInsideBuilding() == 0)
    {
        HurtUnit(DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(0), 0);
    }
    return true;
}

bool AVisitorInterface::ExecuteOrder_DebugScare()
{
    if (GetCurrentlyInsideBuilding() == 0)
    {
        MakePanic(0);
    }
    return true;
}

bool AVisitorInterface::SetBeingRescued()
{
    bool canBeRescued = CanBeRescued();
    if (canBeRescued)
    {
        SetWaitToBeRescued(true, true, false);
        ChangeVisitorState(static_cast<AVisitorData::VisitorStates>(6));
    }
    return canBeRescued;
}

void AVisitorInterface::IncreaseWanderRandomCount(int count)
{
    int maximum = g_8c5588;
    m_ucWanderRandomCount = static_cast<unsigned char>(Toshi::TMath::Min(maximum, m_ucWanderRandomCount + count));
    if (m_ucWanderRandomCount >= g_8c558c)
    {
        m_usFlags |= 2;
    }
}

// Attachments (the things a visitor carries) are not shown while the park is in a time-critical state
void AVisitorInterface::AddAttachment(int animation, int unknown)
{
    if (AParkManager::GetParkManager()->IsTimeCritical() == true)
    {
        return;
    }
    m_pAttachment->SetType(sm_poAllTypes->GetAttachmentTypeData(animation));
    m_pAttachment->Show(unknown, false);
}

// The index of the attachment type being carried, or 7 when none is
int AVisitorInterface::GetCurrentAttachmentType()
{
    if (m_pAttachment->GetState() != 0)
    {
        const AAttachmentObjectTypeData* type = m_pAttachment->GetType();
        for (int i = 0; i < 7; i++)
        {
            if (sm_poAllTypes->GetAttachmentTypeData(i) == type)
            {
                return i;
            }
        }
    }
    return 7;
}

// Opens the park guestbook over the current game state
bool AVisitorInterface::ExecuteOrder_Guestbook()
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new AModalDialogState(&AParkGuestbookDialog::m_sClass));
    return true;
}

// Shows this unit's information over the current game state
bool AVisitorInterface::ExecuteOrder_Passport()
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new AUnitInfoState(m_oProxy));
    return true;
}
