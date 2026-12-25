// AMiniGameState: steps through the targets, from the last one to the first and back.
#include "AMiniGameState.h"

AMiniGameState::Target* AMiniGameState::FindNextTarget(Target* target) const
{
    if (m_oTargets.Count() == 0)
    {
        return 0;
    }
    if (target)
    {
        if (target == m_oTargets.Tail())
        {
            return m_oTargets.Head();
        }
        return target->Next();
    }
    return m_oTargets.Head();
}

AMiniGameState::Target* AMiniGameState::FindPrevTarget(Target* target) const
{
    if (m_oTargets.Count() == 0)
    {
        return 0;
    }
    if (target)
    {
        if (target == m_oTargets.Head())
        {
            return m_oTargets.Tail();
        }
        return target->Prev();
    }
    return m_oTargets.Tail();
}

AMiniGameState::Target* AMiniGameState::NextVisibleTarget(Target* target) const
{
    if (m_oTargets.Count() == 0)
    {
        return 0;
    }
    Toshi::TNodeList<Target>::Iterator first = m_oTargets.Begin();
    Toshi::TNodeList<Target>::Iterator start = first;
    if (target)
    {
        start = target;
    }
    Toshi::TNodeList<Target>::Iterator it = start != m_oTargets.End() ? start : first;
    ++it;
    if (m_oTargets.End() == it.Get())
    {
        it = first;
    }
    while (it != start)
    {
        if (it.Get() && (it->m_iVisible == 1 || it->m_iVisible == 2))
        {
            target = it.Get();
            break;
        }
        ++it;
        if (m_oTargets.End() == it.Get())
        {
            it = first;
        }
    }
    return target;
}

AMiniGameState::Target* AMiniGameState::PrevVisibleTarget(Target* target) const
{
    if (m_oTargets.Count() == 0)
    {
        return 0;
    }
    Toshi::TNodeList<Target>::Iterator first = m_oTargets.Begin();
    Toshi::TNodeList<Target>::Iterator start = first;
    if (target)
    {
        start = target;
    }
    Toshi::TNodeList<Target>::Iterator it = start != m_oTargets.End() ? start : first;
    if (first == it.Get())
    {
        it = m_oTargets.End();
    }
    --it;
    while (it != start)
    {
        if (it.Get() && it->m_iVisible != 0)
        {
            target = it.Get();
            break;
        }
        if (first == it.Get())
        {
            it = m_oTargets.End();
        }
        --it;
    }
    return target;
}
