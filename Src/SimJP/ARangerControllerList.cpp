// ARangerControllerList (SimJP.exe)
#include "AParkManager.h"

void __stdcall ARangerControllerList::InitialiseStatic()
{
}

void __stdcall ARangerControllerList::DeinitialiseStatic()
{
}

float ARangerControllerList::CalculatePriorityModifier(AActualStaffController* controller, AUnit* unit) const
{
    return 1.0f;
}

int ARangerControllerList::CalculateBasePriority(const AUnit* unit, AServiceTarget::TargetType type) const
{
    return 100;
}

ARangerControllerList::ARangerControllerList()
    : AActualStaffControllerList(40, false)
{
    for (int i = 0; i < 7; ++i)
    {
        m_unk28[i] = false;
    }
    m_unk31 = false;
    m_unk2F = true;
    m_unk30 = true;
}

ARangerControllerList::~ARangerControllerList()
{
}
