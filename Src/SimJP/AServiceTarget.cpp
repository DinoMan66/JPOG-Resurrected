// AServiceTarget: a job a member of staff can be sent to.
#include "AServiceTarget.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AServiceTarget)

bool AServiceTarget::IsClaimed() const
{
    return (m_uiFlags & 1) != 0;
}

void AServiceTarget::Unclaim()
{
    m_uiFlags &= ~1;
}

void AServiceTarget::Claim()
{
    m_uiFlags |= 1;
}

bool AServiceTarget::IsUnitTarget() const
{
    return true;
}

void AServiceTarget::SetType(TargetType type)
{
    m_eType = type;
}

AServiceTarget::TargetType AServiceTarget::GetType() const
{
    return m_eType;
}

int AServiceTarget::GetBasePriority() const
{
    return m_iBasePriority;
}

void AServiceTarget::SetBasePriority(int priority)
{
    m_iBasePriority = priority;
}

AUnit* AServiceTarget::GetUnit() const
{
    if (m_pUnitProxy != 0)
    {
        return m_pUnitProxy->m_pUnit;
    }
    return 0;
}

void AServiceTarget::SetPriorityModifier(int index, float modifier)
{
    m_pfPriorityModifiers[index] = modifier;
}

bool AServiceTarget::IsValid() const
{
    return GetUnit() != 0;
}
