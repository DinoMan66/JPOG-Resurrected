// AUnitDinosaur: a dinosaur in the park.
#include "AAccessorTable.h"
#include "TJPShadowFudgeNode.h"
#include "TLightingNode.h"
#include "TTransformObject.h"
#include "TGFXFileInstanceObject.h"
#include "AInstanceNode.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ABaseAccessor.h"
#include "ACreatureSteer.h"
#include "AUnitDinosaur.h"
#include "AParkStatistics.h"
#include "AParkManager.h"
#include "AServiceTarget.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "TNewDelete.h"
#include "AAnimatableObject.h"
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "AUnitTraits.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AUnitDinosaur)

AAccessorTable* AUnitDinosaur::GetAccessorTable()
{
    return &ms_oAccessorTable;
}




int AUnitDinosaur::GetNumTraits() const
{
    return 0x33;
}


bool AUnitDinosaur::IsOrderAllowed_Serum()
{
    if (IsUnitDead() == true)
    {
        return false;
    }
    return AParkManager::GetParkManager()->GetRangerControllerList()->m_iNumControllers > 0;
}

bool __stdcall AUnitDinosaur::MatchIsLiveDinosaur(AUnit* unit)
{
    if (!unit->IsDinosaur())
    {
        return false;
    }
    return !unit->IsUnitDead() ? true : false;
}

void AUnitDinosaur::UpdateDinoSize()
{
}

void __stdcall AUnitDinosaur::ToggleDinoDebugDialogs()
{
    ms_bDinoDebugDialogs = !ms_bDinoDebugDialogs;
}

void AUnitDinosaur::OnAgeChange(EDINOAGECATEGORY previous, EDINOAGECATEGORY age)
{
}

void AUnitDinosaur::SetAnimBreakpoints()
{
}

void AUnitDinosaur::SetRadius(float radius)
{
    m_oSteerTraits.m_unk04 = radius;
}

void AUnitDinosaur::SetMass(float mass)
{
    m_oSteerTraits.m_unk0C = mass;
}

void AUnitDinosaur::Imp_UpdateAesthetics(float deltaTime)
{
    AActiveUnit::Imp_UpdateAesthetics(m_unkB4);
}

bool __stdcall AUnitDinosaur::MatchIsDinosaur(AUnit* unit)
{
    if ((unit->GetUnitFlags() & UNITFLAG_DINOSAUR) != 0)
    {
        return true;
    }
    return false;
}

bool AUnitDinosaur::GetStuckFlag() const
{
    if ((m_ucDinoFlags & 0x20) != 0)
    {
        return true;
    }
    return false;
}

void AUnitDinosaur::SetStuckFlag(bool stuck)
{
    if (stuck)
    {
        m_ucDinoFlags |= 0x20;
    }
    else
    {
        m_ucDinoFlags &= ~0x20;
    }
}

bool AUnitDinosaur::SetHealthFlash()
{
    m_fHealthFlashTime = g_8c5468;
    return true;
}

float AUnitDinosaur::GetRampageTime()
{
    return m_fRampageTime;
}

// Stores the rate the rampage runs down at; a time of 0 is refused and leaves the rate at 1
bool AUnitDinosaur::SetMaxRampageTime(float time)
{
    if (time == 0.0f) {
        m_fRampageRate = 1.0f;
        return false;
    }
    m_fRampageRate = 1.0f / time;
    return true;
}

bool AUnitDinosaur::SetRampageTime(float time)
{
    m_fRampageTime = time;
    return true;
}

AParam AUnitDinosaur::HasBumbleFoot(const AParams& params)
{
    return AParam(m_uiDisease == 5);
}

AParam AUnitDinosaur::HasTickInfestation(const AParams& params)
{
    return AParam(m_uiDisease == 2);
}

const char* AUnitDinosaur::GetKillCauseString(unsigned int cause)
{
    return m_szKillCause[cause];
}

bool AUnitDinosaur::SetKillCause(unsigned int cause)
{
    if (m_uiKillCause == 0)
    {
        m_uiKillCause = cause;
        return true;
    }
    return false;
}

bool AUnitDinosaur::WantKilledEvent() const
{
    if ((m_ucDinoFlags & 0x4) != 0)
    {
        return false;
    }
    return true;
}

int AUnitDinosaur::GetKillCount() const
{
    return m_iKillCount;
}

float AUnitDinosaur::GetKillExpScore() const
{
    return m_fKillExpScore;
}

void AUnitDinosaur::GetExperience(PPropertyValue& value)
{
    value = m_iKillCount;
}

void AUnitDinosaur::GetDNA(PPropertyValue& value)
{
    value = static_cast<int>(m_cDNA);
}

void AUnitDinosaur::GetAge(PPropertyValue& value)
{
    value = m_afVar[10];
}

void AUnitDinosaur::GetSpeciesRating(PPropertyValue& value)
{
    value = static_cast<int>(AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(m_iDinoIndex)->m_uiRating);
}

void AUnitDinosaur::GetSpeciesName(PPropertyValue& value)
{
    value = g_pDinoAllTypes->m_aDinoInfo[m_iDinoIndex].GetScreenName();
}

unsigned int AUnitDinosaur::GetCurrentSerum() const
{
    return m_uiCurrentSerum;
}

void AUnitDinosaur::UseSerum(unsigned int serum)
{
    m_uiCurrentSerum = serum;
}

bool AUnitDinosaur::HasLethalGene() const
{
    if (m_oDNAMod.m_cLethalGene > 0)
    {
        return true;
    }
    return false;
}

float AUnitDinosaur::GetVaccinationEndTime(DISEASE_TYPES disease) const
{
    return m_afVaccinationEndTime[disease];
}

unsigned int AUnitDinosaur::GetDisease() const
{
    return m_uiDisease;
}

bool AUnitDinosaur::IsSick() const
{
    if (m_uiDisease == 0)
    {
        return false;
    }
    if (IsUnitDead() == true)
    {
        return false;
    }
    return true;
}

unsigned int AUnitDinosaur::GetUnitCountIdentifier()
{
    return m_uiUnitCountIdentifier;
}

void AUnitDinosaur::SetUnitCountIdentifier(unsigned int identifier)
{
    m_uiUnitCountIdentifier = identifier;
}

bool AUnitDinosaur::DoesHaveUnitCountIdentifier()
{
    return true;
}

bool AUnitDinosaur::IsOrderAllowed_SpeciesInfo()
{
    return true;
}

bool AUnitDinosaur::ExecuteOrder_Monitor()
{
    return true;
}

bool AUnitDinosaur::ExecuteOrder_Serum()
{
    return true;
}

bool AUnitDinosaur::ExecuteOrder_Analyse()
{
    return true;
}

bool AUnitDinosaur::ShowDetailsIfInfoState()
{
    return true;
}

bool AUnitDinosaur::ExecuteOrder_LethalGene()
{
    m_ucDinoFlags |= 0x8;
    return true;
}

bool AUnitDinosaur::IsOrderAllowed_Move()
{
    if (AParkManager::GetParkManager()->GetRangerControllerList()->m_iNumControllers == 0)
    {
        return false;
    }
    return true;
}

const ASteerTraits* AUnitDinosaur::GetUnitSteerTraits()
{
    return &m_oSteerTraits;
}

void AUnitDinosaur::SetTreeUpdateNeeded(bool needed)
{
    if (needed != true)
    {
        m_ucDinoFlags &= ~0x10;
    }
    else
    {
        m_ucDinoFlags |= 0x10;
    }
}

bool AUnitDinosaur::IsTreeUpdateQueued()
{
    if ((m_ucDinoFlags & 0x10) != 0)
    {
        return true;
    }
    return false;
}

float AUnitDinosaur::GetMusterRange()
{
    return 30.0f;
}

void AUnitDinosaur::MakeStressed()
{
    m_afVar[7] = 1.0f;
}

float AUnitDinosaur::GetLifespan()
{
    return g_pDinoAllTypes->m_aDinoInfo[m_iDinoIndex].GetLifeSpan(m_cDNA);
}

bool AUnitDinosaur::IsProperDinosaur() const
{
    return !g_pDinoAllTypes->m_aDinoInfo[m_iDinoIndex].IsSpecial();
}

const ADinoInfo* AUnitDinosaur::GetDinoInfo() const
{
    return &g_pDinoAllTypes->m_aDinoInfo[m_iDinoIndex];
}

void AUnitDinosaur::GetStatsEx(AUnit::Statistic* statistics, float* values, unsigned int* flags, int count) const
{
}

Toshi::TClass& AUnitDinosaur::GetSteerClass() const
{
    return ACreatureSteer::m_sClass;
}

float AUnitDinosaur::GetDinosaurSize() const
{
    if (m_pAnimatableObject)
        return m_pAnimatableObject->GetModelSize() * m_pfTraits[6];
    return 0.0f;
}

// The named properties that the dialogs read and change.
// factors the class sets up once; what they scale is not known
extern float g_8b7900[2][3][13];
extern float g_8b7a40[6];
extern float g_8c5498;
extern float g_8c549c;
extern float g_8c54a0;
extern float g_8c54a4;
extern float g_8c54a8;
extern float g_8c54ac;

void __stdcall AUnitDinosaur::InitialiseStatic()
{
    ms_oAccessorTable.Initialise(0);
    ms_oAccessorTable.AddAccessor("SpeciesName",
        static_cast<AAccessor::GetFunction>(&AUnitDinosaur::GetSpeciesName));
    ms_oAccessorTable.AddAccessor("SpeciesRating",
        static_cast<AAccessor::GetFunction>(&AUnitDinosaur::GetSpeciesRating));
    ms_oAccessorTable.AddAccessor("SpeciesEra",
        static_cast<AAccessor::GetFunction>(&AUnitDinosaur::GetSpeciesEra));
    ms_oAccessorTable.AddAccessor("Age",
        static_cast<AAccessor::GetFunction>(static_cast<void (AUnitDinosaur::*)(PPropertyValue&)>(&AUnitDinosaur::GetAge)));
    ms_oAccessorTable.AddAccessor("Lifespan",
        static_cast<AAccessor::GetFunction>(&AUnitDinosaur::GetLifespan));
    ms_oAccessorTable.AddAccessor("Health",
        static_cast<AAccessor::GetFunction>(static_cast<void (AUnitDinosaur::*)(PPropertyValue&)>(&AUnitDinosaur::GetHealth)));
    ms_oAccessorTable.AddAccessor("DNA",
        static_cast<AAccessor::GetFunction>(&AUnitDinosaur::GetDNA));
    ms_oAccessorTable.AddAccessor("Experience",
        static_cast<AAccessor::GetFunction>(static_cast<void (AUnitDinosaur::*)(PPropertyValue&)>(&AUnitDinosaur::GetExperience)));
    ms_oAccessorTable.AddAccessor("Activity",
        static_cast<AAccessor::GetFunction>(&AUnitDinosaur::GetActivity));
    ms_oAccessorTable.AddAccessor("CurrDiseaseName",
        static_cast<AAccessor::GetFunction>(&AUnitDinosaur::GetDiseaseName));
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 13; k++)
            {
                g_8b7900[i][j][k] = 1.0f;
            }
        }
    }
    g_8b7900[0][0][5] = 2.0f;
    g_8b7900[0][0][6] = 2.0f;
    g_8b7900[1][0][7] = 2.0f;
    g_8b7900[1][1][0] = 1.0f;
    g_8b7a40[0] = g_8c5498;
    g_8b7a40[1] = g_8c549c;
    g_8b7a40[2] = g_8c54a0;
    g_8b7a40[3] = g_8c54a4;
    g_8b7a40[4] = g_8c54a8;
    g_8b7a40[5] = g_8c54ac;
    StaticGetOrders();
}

// Monitoring is never offered for a dinosaur, dead or alive
bool AUnitDinosaur::IsOrderAllowed_Monitor()
{
    if (IsUnitDead() == true)
    {
        return false;
    }
    return false;
}

// The lethal gene can be switched on by a ranger team for a dinosaur that carries it (flag bit 0) and has not had it
// switched on yet (flag bit 3)
bool AUnitDinosaur::IsOrderAllowed_LethalGene()
{
    if (IsUnitDead() == true)
    {
        return false;
    }
    if (AParkManager::GetParkManager()->GetRangerControllerList()->m_iNumControllers == 0)
    {
        return false;
    }
    if ((m_ucDinoFlags & 1) && !(m_ucDinoFlags & 8))
    {
        return true;
    }
    return false;
}

// A dinosaur is shown by its species' name
Toshi::TLString AUnitDinosaur::Imp_GetScreenName() const
{
    return g_pDinoAllTypes->m_aDinoInfo[m_iDinoIndex].GetScreenName();
}

void AUnitDinosaur::GetLifespan(PPropertyValue& value)
{
    value = g_pDinoAllTypes->m_aDinoInfo[m_iDinoIndex].GetLifeSpan(m_cDNA);
}

// Dinosaur classes 2 and 3 eat meat
bool AUnitDinosaur::IsCarnivore() const
{
    unsigned int dinoClass = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(m_iDinoIndex)->m_uiDinoClass;
    bool carnivore = dinoClass == 3 || dinoClass == 2 ? true : false;
    return carnivore == true;
}

// With the debug dialogs switched on a dinosaur shows its debug dialog instead of the usual one
AGameDialog* AUnitDinosaur::GetDialog() const
{
    if (ms_bDinoDebugDialogs)
    {
        return AGUISystem::GetGUISystem()->GetCachedGameDialog(&AUnitDinosaurDebugDialog::m_sClass);
    }
    return AUnit::GetDialog();
}

bool AUnitDinosaur::IsEnraged() const
{
    // drive 0x10 is the enraged drive
    if (GetCurrentDrive() != 0x10)
    {
        return false;
    }
    return true;
}

// Priority that a subdue request is queued with; file static of the original, not exported.
extern int g_8c56e8;

// The ranger orders below need a ranger team, and most need the auto-pilot upgrade.
bool AUnitDinosaur::IsOrderAllowed_Subdue()
{
    if (IsUnitDead() != true)
    {
        ARangerControllerList* rangers = AParkManager::GetParkManager()->GetRangerControllerList();
        if (rangers->m_iNumControllers > 0)
        {
            return rangers->HaveUpgrade(ARangerControllerList::UPGRADE_AUTO_PILOT) ? true : false;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool AUnitDinosaur::ExecuteOrder_Subdue()
{
    AServiceTarget* target = new AServiceTarget(this, static_cast<AServiceTarget::TargetType>(4), g_8c56e8, 0);
    AParkManager::GetParkManager()->GetRangerControllerList()->AddServiceTargetWithDialog(target);
    return true;
}

bool AUnitDinosaur::IsOrderAllowed_Retire()
{
    if (IsUnitDead() != true)
    {
        ARangerControllerList* rangers = AParkManager::GetParkManager()->GetRangerControllerList();
        return rangers->m_iNumControllers > 0 && rangers->m_abHaveUpgrade[ARangerControllerList::UPGRADE_RETIRE]
            ? (rangers->m_abHaveUpgrade[ARangerControllerList::UPGRADE_AUTO_PILOT] ? true : false)
            : false;
    }
    return false;
}

bool AUnitDinosaur::IsOrderAllowed_Analyse()
{
    if (IsUnitDead() != true)
    {
        ARangerControllerList* rangers = AParkManager::GetParkManager()->GetRangerControllerList();
        if (rangers->m_iNumControllers > 0)
        {
            return rangers->HaveUpgrade(ARangerControllerList::UPGRADE_AUTO_PILOT) ? true : false;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool AUnitDinosaur::IsOrderAllowed_Heal()
{
    if (IsUnitDead() != true)
    {
        ARangerControllerList* rangers = AParkManager::GetParkManager()->GetRangerControllerList();
        return rangers->m_iNumControllers > 0 && rangers->m_abHaveUpgrade[ARangerControllerList::UPGRADE_HEAL]
            ? (rangers->m_abHaveUpgrade[ARangerControllerList::UPGRADE_AUTO_PILOT] ? true : false)
            : false;
    }
    return false;
}

bool AUnitDinosaur::IsOrderAllowed_Vaccinate()
{
    if (IsUnitDead() == true)
    {
        return false;
    }
    bool allowed = true;
    allowed &= AParkManager::GetParkManager()->GetRangerControllerList()->m_iNumControllers > 0;
    allowed &= AParkManager::GetParkManager()->GetRangerControllerList()->m_abHaveUpgrade[ARangerControllerList::UPGRADE_AUTO_PILOT];
    return allowed;
}

// Dinosaur classes 2 and 3 are the carnivores (name: guess, from the matcher names).
static inline bool IsCarnivoreClass(AUnit* unit)
{
    int dinoClass = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(static_cast<AUnitDinosaur*>(unit)->GetDinoIndex())->GetDinoClass();
    return dinoClass == 3 || dinoClass == 2;
}

bool __stdcall AUnitDinosaur::MatchIsLiveHerbivoreDinosaur(AUnit* unit)
{
    if (!unit->IsDinosaur() || IsCarnivoreClass(unit))
    {
        return false;
    }
    return !unit->IsUnitDead() ? true : false;
}

bool __stdcall AUnitDinosaur::MatchIsLiveCarnivoreDinosaur(AUnit* unit)
{
    if (!unit->IsDinosaur() || !IsCarnivoreClass(unit))
    {
        return false;
    }
    return !unit->IsUnitDead() ? true : false;
}

bool __stdcall AUnitDinosaur::MatchIsLiveSickHerbivoreDinosaur(AUnit* unit)
{
    return unit->IsDinosaur() && !IsCarnivoreClass(unit) && unit->IsSick() && (!unit->IsUnitDead() ? true : false);
}

bool __stdcall AUnitDinosaur::MatchIsLiveSickCarnivoreDinosaur(AUnit* unit)
{
    int dinoClass;
    return unit->IsDinosaur()
        && ((dinoClass = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(static_cast<AUnitDinosaur*>(unit)->GetDinoIndex())->GetDinoClass()) == 3
            || dinoClass == 2)
        && unit->IsSick() && (!unit->IsUnitDead() ? true : false);
}

// A dinosaur still counted in the park (flag bit 1) is taken off the counts when it is destroyed
void AUnitDinosaur::OnDestroy()
{
    if (m_ucDinoFlags & 2)
    {
        AParkManager::GetParkStats()->AccumulateStatistic(static_cast<AParkStatistics::StatisticType>(11), -1.0f);
        AParkManager::GetDNAManager()->GetDinoList()->HaveDestroyedDinosaur(this);
        m_ucDinoFlags &= ~2;
    }
    AActiveUnit::OnDestroy();
}

int AUnitDinosaur::GetTraitIndex(const Toshi::TCString& name)
{
    for (int i = 0; i < 18; i++)
    {
        if (name.CompareNoCase(AUnitTraits::GetTraitStringDirect(static_cast<ETRAIT_TYPES>(3), i), -1) == 0)
        {
            return i;
        }
    }
    return AActiveUnit::GetTraitIndex(name);
}

bool __stdcall AUnitDinosaur::MatchIsLiveSickDinosaur(AUnit* unit)
{
    return unit->IsDinosaur() && unit->IsSick() && (!unit->IsUnitDead() ? true : false);
}

// An enraged dinosaur that has not been knocked out
bool __stdcall AUnitDinosaur::MatchIsLiveEnragedDinosaur(AUnit* unit)
{
    AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(unit);
    return unit->IsDinosaur() && dinosaur->IsEnraged() && !dinosaur->IsComatose() && (!unit->IsUnitDead() ? true : false);
}

void AUnitDinosaur::EnableShadow(bool enable)
{
    Toshi::TTransformObject* transform = m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance()->GetTransformObject();
    AGameController* gameController = g_oTheApp.GetRootTask()->GetGameController();
    if (enable)
    {
        transform->SetParent(gameController->m_apShadowingGroups[1]);
    }
    else
    {
        transform->SetParent(gameController->m_apSceneGroups[1]);
    }
}
