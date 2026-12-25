// AActualStaffControllerList: the jobs of its staff.
#include "AActualStaffControllerList.h"
#include "ASaveData.h"

AActualStaffControllerList::AActualStaffControllerList(int maxControllers, bool cleaners)
    : m_iNumControllers(0), m_iMaxControllers(maxControllers), m_bCleaners(cleaners), m_iTotalNumStaff(0)
{
    m_apControllers = new AActualStaffController*[maxControllers];
    for (int i = 0; i < m_iMaxControllers; i++)
    {
        m_apControllers[i] = 0;
    }
}

int AActualStaffControllerList::AddController(AActualStaffController* controller)
{
    m_iNumControllers++;
    for (int i = 0; i < m_iMaxControllers; i++)
    {
        if (m_apControllers[i] == 0)
        {
            m_apControllers[i] = controller;
            UpdateAllServiceTargetPriorityModifiers();
            return i;
        }
    }
    return 0;
}

void AActualStaffControllerList::AddServiceTarget(AServiceTarget* target)
{
    if (ServiceTargetExists(target))
    {
        delete target;
        return;
    }
    target->SetBasePriority(CalculateBasePriority(target));
    if (m_bCleaners == true)
    {
        target->SetNumModPriorities(m_iMaxControllers);
        SetServiceTargetPriorityModifiers(target);
    }
    m_oServiceTargets.InsertTail(target);
}

AServiceTarget* AActualStaffControllerList::UpdateServiceTarget(AUnit* unit, AServiceTarget::TargetType type)
{
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != Toshi::TNodeList<AServiceTarget>::Iterator(m_oServiceTargets.End()); ++it)
    {
        if (it->IsMatch(unit) == true)
        {
            it->SetBasePriority(CalculateBasePriority(unit, type));
            it->m_eType = type;
            return it.Get();
        }
    }
    return AddServiceTarget(unit, type);
}

void AActualStaffControllerList::RemoveServiceTarget(AUnit* unit)
{
    Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin();
    while (it != Toshi::TNodeList<AServiceTarget>::Iterator(m_oServiceTargets.End()))
    {
        if (it->IsMatch(unit) == true)
        {
            AServiceTarget* target = it.Get();
            ++it;
            m_oServiceTargets.Remove(target);
            ServiceTargetRemoved(target);
            delete target;
        }
        else
        {
            ++it;
        }
    }
}

void AActualStaffControllerList::RemoveServiceTarget(const AServiceTarget* target)
{
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != Toshi::TNodeList<AServiceTarget>::Iterator(m_oServiceTargets.End()); ++it)
    {
        if (target == it.Get())
        {
            AServiceTarget* removed = it.Get();
            m_oServiceTargets.Remove(removed);
            ServiceTargetRemoved(removed);
            delete removed;
            return;
        }
    }
}

void AActualStaffControllerList::RemoveServiceTarget(AServiceTarget* target)
{
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != Toshi::TNodeList<AServiceTarget>::Iterator(m_oServiceTargets.End()); ++it)
    {
        if (it->IsMatch(*target) == true)
        {
            AServiceTarget* removed = it.Get();
            m_oServiceTargets.Remove(removed);
            delete removed;
            return;
        }
    }
}

bool AActualStaffControllerList::OperateOnStaff(bool (__stdcall *function)(AUnitStaff* staff))
{
    bool result = false;
    for (int i = 0; i < m_iMaxControllers; i++)
    {
        if (m_apControllers[i])
        {
            int numStaff = m_apControllers[i]->GetNumStaff();
            for (int j = 0; j < numStaff; j++)
            {
                AUnitStaff* staff = m_apControllers[i]->GetStaff(j);
                if (staff)
                {
                    result |= function(staff);
                }
            }
        }
    }
    return result;
}

bool AActualStaffControllerList::Deserialise(ASaveData& data)
{
    m_oServiceTargets.DeleteAll();
    data.f4e9050(m_oServiceTargets);
    return true;
}

bool AActualStaffControllerList::Serialise(ASaveData& data)
{
    data.f4e9330(m_oServiceTargets);
    return true;
}

AActualStaffControllerList::~AActualStaffControllerList()
{
    delete[] m_apControllers;
}
