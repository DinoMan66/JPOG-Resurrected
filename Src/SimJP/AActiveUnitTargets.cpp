// AActiveUnit: finding targets and the members that the script functions call out of line.
#include "AActiveUnit.h"
#include "AActionValues.h"
#include "ABehavoirSimLOD.h"
#include "AAnimatableObject.h"
#include "AFlock.h"
#include "AFlockManager.h"
#include "ALocatorSet.h"
#include "AParams.h"
#include "APerception.h"
#include "ARandomAnimations.h"
#include "ASteer.h"
#include "AUnitBehaviour.h"
#include "AUnitDinosaur.h"
#include "AUnitManager.h"
#include "AUnitNNPerception.h"

bool AActiveUnit::AcquireTarget(const Toshi::TCString& name, bool (*compare)(const AUnit&, const AUnit&, const AUnit*, bool&), Toshi::TManagedPtr<AUnitProxy>& target)
{
    if (m_pPerception)
    {
        APerception::AvailabilityType type = APerception::GetAvailabilityTypeFromName(name);
        if (type == 11)
        {
            return false;       // no such name
        }
        unsigned int uid;
        if (compare)
        {
            uid = m_pPerception->GetHighestUnitUID(type, *this, compare);
        }
        else
        {
            uid = m_pPerception->GetHighestUnitUID(type, *this);
        }
        if (uid != 0)
        {
            m_pUnitManager->UnitRetrieveByUID(uid, target);
            if (target->GetUnit())
            {
                return true;
            }
        }
    }
    target = 0;
    return false;
}

bool AActiveUnit::AcquireTarget(bool (*compare)(const AUnit&, const AUnit&, const AUnit*, bool&), Toshi::TManagedPtr<AUnitProxy>& target)
{
    if (m_pPerception)
    {
        unsigned int uid = m_pPerception->GetHighestUnitUID(*this, compare);
        if (uid != 0)
        {
            m_pUnitManager->UnitRetrieveByUID(uid, target);
            if (target->GetUnit())
            {
                return true;
            }
        }
    }
    target = 0;
    return false;
}

void AActiveUnit::LeaveFlock()
{
    if (m_pFlock)
    {
        if (m_uiActiveFlags & 0x4000)
        {
            m_uiActiveFlags &= ~0x4000;
            m_pFlock->SetFlockNeed(1, false);
        }
        m_pUnitManager->GetFlockManager()->LeaveFlock(m_pFlock, m_uiUID);
        SetFlock(0);
    }
}

void AActiveUnit::DrivesSwitched()
{
    if (m_pSteer)
    {
        m_pSteer->m_fSpeedModifier = 1.0f;
    }
    if (m_pAnimatableObject)
    {
        m_pAnimatableObject->m_pRandomAnimations->Clear();
        m_pAnimatableObject->RemoveAllNotifications();
    }
    AUnitManager::GetUnitManager()->FastLookupRemove(*this, m_unkA4[1]);
    AUnitManager::GetUnitManager()->FastLookupInsert(*this, GetCurrentDrive());
    m_oActionUnit = 0;
}

AParam AActiveUnit::SendEnclosureEvent(const char* name)
{
    if (!IsDinosaur())
    {
        return AParam(false);
    }
    int action = AActionValues::GetID(name);
    if (action < 0)
    {
        return AParam(false);
    }
    AUnit* target = GetTargetedUnit();
    AUnitManager::GetUnitManager()->ThrowActionEvent(static_cast<AActionValues::AActionTypes>(action), this, target);
    return AParam(true);
}

bool AActiveUnit::IsUnitScaredOfMe(AUnit& unit)
{
    if (unit.GetNNPerception()->GetOutputType(*this, static_cast<NNPERCEPTION_OUTPUTS>(0), 1.0f) == 3)
    {
        return true;
    }
    return false;
}

void AActiveUnit::SetIsNearLure(const Toshi::TManagedPtr<AUnitProxy>& lure)
{
    if (IsNearLure() != true)
    {
        m_uiActiveFlags |= 0x100000;
        m_unk184 = 0.0f;
        m_oNearbyLure = lure;
    }
}

bool AActiveUnit::IsUnitDead() const
{
    if (m_afVar[11] < Toshi::TMath::FLOATEPSILON || (m_uiActiveFlags & 0x1) || IsDying() == true)
    {
        return true;
    }
    return false;
}

int AActiveUnit::GetVarIndex(const Toshi::TCString& name)
{
    for (int i = 0; i < 13; i++)
    {
        if (name.CompareNoCase(m_szVarNames[i], -1) == 0)
        {
            return i;
        }
    }
    return -1;
}

unsigned char AActiveUnit::GetCurrentDrive() const
{
    if (m_uiActiveFlags & 0x2000000)
    {
        return ADrivesEnumeration::DRIVE_STRESS;
    }
    if (m_uiActiveFlags & 0x40000000)
    {
        return ADrivesEnumeration::DRIVE_FLEE;
    }
    if (m_unkA4[0] == ADrivesEnumeration::DRIVE_COMMAND)
    {
        if (m_uiActiveFlags & 0x80000)
        {
            return ADrivesEnumeration::DRIVE_HURT;
        }
        if (m_pBehaviour)
        {
            return m_pBehaviour->GetPrevBehaviour();
        }
    }
    else if (m_unkA4[0] == ADrivesEnumeration::DRIVE_FLOCK)
    {
        if (m_pBehaviour)
        {
            return m_pBehaviour->GetPrevBehaviour();
        }
    }
    else if (m_unkA4[0] == ADrivesEnumeration::DRIVE_EAT)
    {
        if (IsDinosaur() && static_cast<const AUnitDinosaur*>(this)->IsCarnivore())
        {
            if (m_afVar[0] > 0.6f)
            {
                return ADrivesEnumeration::DRIVE_HUNT;
            }
            return m_unkA4[0];
        }
    }
    return m_unkA4[0];
}

bool AActiveUnit::SetCommandMode()
{
    if (m_pDriveManager)
    {
        m_pDriveManager->m_ucPrimaryDrive = ADrivesEnumeration::DRIVE_COMMAND;
    }
    m_unkA4[0] = ADrivesEnumeration::DRIVE_COMMAND;
    m_unkA4[1] = ADrivesEnumeration::DRIVE_COMMAND;
    m_unkA4[2] = 0;
    return true;
}

// The filters below choose between the units that the perception offers: 'unit' is the one that looks, 'other' the
// candidate and 'best' the best one so far. They give back whether the candidate is allowed and set 'better'.
bool AActiveUnit::IsPlaymateCompare(const AUnit& unit, const AUnit& other, const AUnit*, bool&)
{
    if (other.IsDinosaur() != true)
    {
        return false;
    }
    return unit.IsPlaymate(other.GetUnitFlagID());
}

// Prefers the playmate with the largest flock that still has room
bool AActiveUnit::IsFlockPlaymateCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& better)
{
    if (other.IsDinosaur() != true)
    {
        return false;
    }
    bool isPlaymate = unit.IsPlaymate(other.GetUnitFlagID());
    if (isPlaymate == true && best)
    {
        AFlock* flock = other.GetFlock();
        AFlock* bestFlock = best->GetFlock();
        if (bestFlock)
        {
            if (flock && !flock->IsFlockFull() && flock->GetFlockSize() > bestFlock->GetFlockSize())
            {
                better = true;
            }
        }
        else if (flock)
        {
            if (flock->IsFlockFull() == true)
            {
                isPlaymate = false;
            }
            else
            {
                better = true;
            }
        }
    }
    return isPlaymate;
}

bool AActiveUnit::KnockMusterCompare(const AUnit& unit, const AUnit& other, const AUnit*, bool&)
{
    if (other.IsDinosaur() && other.IsSameSpecies(unit))
    {
        const AUnitDinosaur& dino = static_cast<const AUnitDinosaur&>(other);
        const_cast<AUnitDinosaur&>(dino).MusterUnit(Toshi::TVector3::VEC_POSX, unit, static_cast<AUnitDinosaur::EMUSTERPRIORITY>(1));
        return true;
    }
    return false;
}

bool AActiveUnit::LatchUnitCompare(const AUnit&, const AUnit& other, const AUnit*, bool&)
{
    if (other.IsA(AVisibleUnit::m_sClass) != true)
    {
        return false;
    }
    bool canLatch = static_cast<const AVisibleUnit&>(other).m_pAnimatableObject->GetLocatorSet()->GetFlags(1);
    if (canLatch == true)
    {
        canLatch = !other.IsVehicle();
    }
    return canLatch;
}

bool AActiveUnit::FoodPreferredCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& better)
{
    if (best)
    {
        if (unit.IsPreferredPrey(other.GetUnitFlagID()) == true)
        {
            if (!unit.IsPreferredPrey(best->GetUnitFlagID()))
            {
                better = true;
            }
        }
        else if (other.GetNNPerception() && best->GetNNPerception())
        {
            const float* inputs = other.GetNNPerception()->GetInputs();
            const float* bestInputs = best->GetNNPerception()->GetInputs();
            if (inputs[1] < bestInputs[1])
            {
                better = true;
            }
        }
    }
    return true;
}

bool AActiveUnit::IsNonCannibalFoodTargetCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& better)
{
    bool isSameSpecies = unit.IsSameSpecies(other);
    if (isSameSpecies == true)
    {
        return false;
    }
    if (other.IsHuman() != true)
    {
        if (other.IsUnitWaitingToDie() == true)
        {
            return false;
        }
        if (other.IsUnitAttached() == true)
        {
            return false;
        }
    }
    if (best && unit.IsPreferredPrey(other.GetUnitFlagID()) == true && !unit.IsPreferredPrey(best->GetUnitFlagID()))
    {
        better = true;
    }
    return true;
}

bool AActiveUnit::DiffNoAttackTypeUnitCompare(const AUnit& unit, const AUnit& other, const AUnit*, bool&)
{
    if (other.IsUnitDead() == true || other.IsHelicopter() == true || other.IsBuilding() == true || unit.IsSameSpecies(other) == true)
    {
        return false;
    }
    if (other.IsUnitDead() == true)
    {
        return false;
    }
    if (other.IsDinosaur())
    {
        unsigned int noAttackFlags = static_cast<const AActiveUnit&>(unit).m_uiNoAttackFlags;
        bool isCarnivore = static_cast<const AUnitDinosaur&>(other).IsCarnivore();
        if ((noAttackFlags & 1) && isCarnivore)
        {
            return false;
        }
        if ((noAttackFlags & 2) && !isCarnivore)
        {
            return false;
        }
    }
    return true;
}
