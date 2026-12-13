// AUnitDinosaur: a dinosaur in the park.
#include "ACreatureSteer.h"
#include "AUnitDinosaur.h"
#include "TNewDelete.h"
#include "AAnimatableObject.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitDinosaur)

AAccessorTable* AUnitDinosaur::GetAccessorTable()
{
    return &ms_oAccessorTable;
}

AAccessorTable* __stdcall AUnitDinosaur::StaticGetAccessorTable()
{
    return &ms_oAccessorTable;
}

unsigned int AUnitDinosaur::GetKillCause() const
{
    return m_uiKillCause;
}

const AGeneticMod& AUnitDinosaur::GetDNAMod() const
{
    return m_oDNAMod;
}

int AUnitDinosaur::GetNumTraits() const
{
    return 0x33;
}

int AUnitDinosaur::GetDinoIndex()
{
    return m_iDinoIndex;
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
    if ((unit->GetUnitFlags() & UNITFLAG_DINOSAUR) == 0)
    {
        return false;
    }
    if (!unit->IsUnitDead())
    {
        return true;
    }
    return false;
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
    f4bfad0(m_unkB4);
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
    return ms_apszKillCauses[cause];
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
    value = static_cast<int>(g_pDinoAllTypes->m_aDinoInfo[m_iDinoIndex].m_uiRating);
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
