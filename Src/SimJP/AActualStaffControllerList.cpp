// AActualStaffControllerList: the controllers of one kind of staff.
#include "AActualStaffControllerList.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AActualStaffControllerList)

int AActualStaffControllerList::NumTargetsRemaining() const
{
    return m_oServiceTargets.Count();
}

int AActualStaffControllerList::GetTotalNumStaff()
{
    return m_iTotalNumStaff;
}

int AActualStaffControllerList::GetMaxControllers()
{
    return m_iMaxControllers;
}

int AActualStaffControllerList::GetNumControllers()
{
    return m_iNumControllers;
}

void AActualStaffControllerList::Create()
{
}

void AActualStaffControllerList::StaffRemoved()
{
    m_iTotalNumStaff--;
}

void AActualStaffControllerList::StaffAdded()
{
    m_iTotalNumStaff++;
}

void AActualStaffControllerList::RemoveController(int index)
{
    m_apControllers[index] = NULL;
    m_iNumControllers--;
}

bool AActualStaffControllerList::ServiceTargetExists(AServiceTarget* target)
{
    return FindServiceTarget(target) != 0;
}

// Service targets are saved by their position in the list (-1 when not in it)
int AActualStaffControllerList::GetSerialisationReference(AServiceTarget* target)
{
    int reference = 0;
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != m_oServiceTargets.End(); ++it, reference++)
    {
        if (it == target)
        {
            return reference;
        }
    }
    return -1;
}

AServiceTarget* AActualStaffControllerList::DeserialiseLinkReference(int reference)
{
    if (reference >= 0)
    {
        int index = 0;
        for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != m_oServiceTargets.End(); ++it, index++)
        {
            if (index == reference)
            {
                return it.Get();
            }
        }
    }
    return 0;
}

int AActualStaffControllerList::NumUnclaimedTargets() const
{
    int count = 0;
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != m_oServiceTargets.End(); ++it)
    {
        if (!it->IsClaimed())
        {
            count++;
        }
    }
    return count;
}

const AServiceTarget* AActualStaffControllerList::FindServiceTarget(AUnit* unit)
{
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != Toshi::TNodeList<AServiceTarget>::Iterator(m_oServiceTargets.End()); ++it)
    {
        if (it->IsMatch(unit) == true)
        {
            return it.Get();
        }
    }
    return 0;
}

void AActualStaffControllerList::UnclaimServiceTarget(AUnit* unit)
{
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != Toshi::TNodeList<AServiceTarget>::Iterator(m_oServiceTargets.End()); ++it)
    {
        if (it->IsMatch(unit) == true)
        {
            it->m_uiFlags &= ~1;
        }
    }
}

const AServiceTarget* AActualStaffControllerList::FindServiceTarget(AServiceTarget* target)
{
    const AServiceTarget* found = 0;
    for (Toshi::TNodeList<AServiceTarget>::Iterator it = m_oServiceTargets.Begin(); it != Toshi::TNodeList<AServiceTarget>::Iterator(m_oServiceTargets.End()); ++it)
    {
        if (it->IsMatch(*target) == true)
        {
            found = it.Get();
            break;
        }
    }
    return found;
}

void AActualStaffControllerList::UpdateAllServiceTargetPriorityModifiers()
{
    if (m_bCleaners == true)
    {
        Toshi::TNodeList<AServiceTarget>::Iterator it(m_oServiceTargets.Begin());
        Toshi::TNodeList<AServiceTarget>::Iterator end(m_oServiceTargets.End());
        while (it != end)
        {
            SetServiceTargetPriorityModifiers(it.Get());
            ++it;
        }
    }
}
