// AServiceTarget: a job a member of staff can be sent to.
#include "AServiceTarget.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AServiceTarget)

AServiceTarget::AServiceTarget()
    : m_iBasePriority(0),
      m_iMaxModPriorities(0),
      m_pfPriorityModifiers(0),
      m_uiFlags(0),
      m_eType(static_cast<TargetType>(0)),
      m_oUnitProxy()
{
}

AServiceTarget::AServiceTarget(AUnit* unit, TargetType type, int priority, int numModPriorities)
    : m_iBasePriority(priority),
      m_iMaxModPriorities(numModPriorities),
      m_pfPriorityModifiers(0),
      m_uiFlags(0),
      m_eType(type)
{
    if (unit)
    {
        m_oUnitProxy = unit->m_oProxy;
    }
    SetNumModPriorities(m_iMaxModPriorities);
}

AServiceTarget::~AServiceTarget()
{
    if (m_iMaxModPriorities > 0)
    {
        tfree(m_pfPriorityModifiers);
    }
}

bool AServiceTarget::IsUnitTarget() const
{
    return true;
}

void AServiceTarget::SetType(TargetType type)
{
    m_eType = type;
}

int AServiceTarget::GetBasePriority() const
{
    return m_iBasePriority;
}

AUnit* AServiceTarget::GetUnit() const
{
    return m_oUnitProxy == 0 ? 0 : m_oUnitProxy->GetUnit();
}

bool AServiceTarget::IsMatch(AUnit* unit) const
{
    AUnit* target = m_oUnitProxy == 0 ? 0 : m_oUnitProxy->GetUnit();
    return target == unit;
}

void AServiceTarget::SetPriorityModifier(int index, float modifier)
{
    m_pfPriorityModifiers[index] = modifier;
}

// A target flagged as ignored (flag 1) has no priority at all.
float AServiceTarget::GetModifiedPriority(int index)
{
    if ((m_uiFlags & 1) == 0)
    {
        return m_iBasePriority * m_pfPriorityModifiers[index];
    }
    return 0.0f;
}

void AServiceTarget::SetNumModPriorities(int count)
{
    m_iMaxModPriorities = count;
    if (count > 0)
    {
        tfree(m_pfPriorityModifiers);
        m_pfPriorityModifiers = static_cast<float*>(tmalloc(m_iMaxModPriorities * sizeof(float), 0, -1));
        for (int i = 0; i < m_iMaxModPriorities; i++)
        {
            m_pfPriorityModifiers[i] = 0.0f;
        }
    }
}

bool AServiceTarget::IsMatch(AServiceTarget& target) const
{
    if (target.m_eType != m_eType)
    {
        return false;
    }
    if (target.GetUnit() != GetUnit())
    {
        return false;
    }
    return true;
}
