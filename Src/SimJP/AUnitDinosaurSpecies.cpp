// AUnitDinosaur: species, sickness and size.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitDinosaur.h"
#include "AAnimatableObject.h"
#include "ACreatureSteer.h"
#include "ADNAManager.h"
#include "ADinoConstants.h"
#include "ADinoList.h"
#include "AMiniGameState.h"
#include "AParkManager.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "AUnitFactoryUnitType.h"

void AUnitDinosaur::SubdueDino(float amount)
{
    m_afVar[4] = amount;
    m_afVar[11] *= 0.9f;
    m_afVar[7] *= 0.3f;
    ForceDriveRefresh();
}

void AUnitDinosaur::BloodCallback(const AAnimBreakpoint* breakpoint)
{
    if (m_oTargetedUnit == 0 || m_oTargetedUnit->m_pUnit == 0)
    {
        return;
    }
    AUnit* target = m_oTargetedUnit->m_pUnit;
    if (target->IsWaste() == true || target->IsTree() == true || target->IsBuilding() == true || target->IsWall() == true
        || target->IsVehicle() == true || target->IsLure() == true)
    {
        return;
    }
    AVisibleUnit::BloodCallback(breakpoint);
}

void AUnitDinosaur::SetSize(float size)
{
    GetAnimatableObject()->SetModelSize(size);
    GetAnimatableObject()->SetWalkAnimSpeed(m_unk224 / size);
    GetAnimatableObject()->SetRunAnimSpeed(m_unk228 / size);
}

int __stdcall AUnitDinosaur::GetNumSickDinosaurs()
{
    int count = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
    {
        if ((it->GetUnitFlags() & UNITFLAG_DYING) == 0 && (it->GetUnitFlags() & UNITFLAG_DINOSAUR) != 0 && !it->IsUnitDead() && it->IsSick())
        {
            count++;
        }
    }
    return count;
}

void AUnitDinosaur::GetSpeciesEra(PPropertyValue& value)
{
    const ADinoInfo* info = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(m_iDinoIndex);
    value = Toshi::TSystem::GetLocale()->Get(ADinoConstants::PeriodNames[info->GetPeriod()]);
}

bool AUnitDinosaur::SetKillCause(const Toshi::TCString& cause)
{
    for (int i = 0; i < 9; i++)
    {
        if (cause.CompareNoCase(m_szKillCause[i], -1) == 0)
        {
            SetKillCause(i);
            return true;
        }
    }
    return false;
}

AParam AUnitDinosaur::SetMusterSteering(const AParams& params)
{
    if (params.GetParam(0).GetBool())
    {
        m_oSteerTraits.m_unk24 = 0.6f;
        m_oSteerTraits.m_unk28 = 1.0f;
        m_oSteerTraits.m_unk10 = 5.0f;
    }
    else
    {
        m_oSteerTraits.m_unk24 = m_pTypeInfo->GetSteerTraits()->m_unk24;
        m_oSteerTraits.m_unk28 = m_pTypeInfo->GetSteerTraits()->m_unk28;
        m_oSteerTraits.m_unk10 = m_pTypeInfo->GetSteerTraits()->m_unk10;
    }
    return AParam();
}

// The original has the same body as the carnivore version below.
bool __stdcall AUnitDinosaur::MatchIsLiveEnragedHerbivoreDinosaur(AUnit* unit)
{
    int dinoClass;
    AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(unit);
    return unit->IsDinosaur()
        && ((dinoClass = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(dinosaur->GetDinoIndex())->GetDinoClass()) == 3
            || dinoClass == 2)
        && dinosaur->IsEnraged() && !dinosaur->IsComatose() && (!unit->IsUnitDead() ? true : false);
}

bool __stdcall AUnitDinosaur::MatchIsLiveEnragedCarnivoreDinosaur(AUnit* unit)
{
    int dinoClass;
    AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(unit);
    return unit->IsDinosaur()
        && ((dinoClass = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(dinosaur->GetDinoIndex())->GetDinoClass()) == 3
            || dinoClass == 2)
        && dinosaur->IsEnraged() && !dinosaur->IsComatose() && (!unit->IsUnitDead() ? true : false);
}

const Toshi::TSphere& AUnitDinosaur::GetBoundingSphere() const
{
    int dinoClass = AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(m_iDinoIndex)->GetDinoClass();
    if (dinoClass == 3 || dinoClass == 1)
    {
        return AVisibleUnit::GetBoundingSphere();
    }
    Toshi::TVector3 centre;
    AMiniGameState::GetUnitCollisionCentre(const_cast<AUnitDinosaur*>(this), centre);
    m_oBoundingSphere = Toshi::TSphere(centre, AMiniGameState::GetUnitCollisionRadius(const_cast<AUnitDinosaur*>(this)));
    return m_oBoundingSphere;
}
