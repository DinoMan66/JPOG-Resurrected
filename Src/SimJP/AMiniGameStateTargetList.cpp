// AMiniGameState: the list of targets.
#include "AMiniGameState.h"
#include "AUnit.h"
#include "AUnitDinosaur.h"
#include "ASteer.h"

void AMiniGameState::SetGenericDestinationTarget(const Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    m_oGenericTarget = proxy;
    m_bGenericDestinationTarget = true;
    m_unk744 = 0.0f;
    m_unk739 = 255;
    m_unk73A = 0;
    m_unk73B = 0;
}

void AMiniGameState::AddProxUnitsToRadar()
{
    AUnit* owner = GetOwner();
    for (Toshi::TArray<ProxUnit>::Iterator it = m_aProxUnits.Begin(); it != m_aProxUnits.End(); ++it)
    {
        AUnit* unit = it->GetUnit();
        if (unit && unit != owner && (unit->m_uiUnitFlags & AUnit::UNITFLAG_HASHING))
        {
            AddUnitToRadar(unit);
        }
    }
}

void AMiniGameState::AddValidTargetsToRadar()
{
    for (Toshi::TNodeList<Target>::Iterator it = m_oTargets.Begin(); it != Toshi::TNodeList<Target>::Iterator(m_oTargets.End()); ++it)
    {
        AUnit* unit = it->GetUnit();
        if (unit)
        {
            AddUnitToRadar(unit);
        }
    }
    Target* target = GetCurrentTarget();
    if (target)
    {
        AUnit* unit = target->GetUnit();
        if (unit)
        {
            ARadarHudElement::Target* radarTarget = m_oRadarHud.f5b5ac0(unit->GetUID());
            if (!radarTarget)
            {
                radarTarget = AddUnitToRadar(unit);
            }
            if (radarTarget)
            {
                radarTarget->f5b5a50(1);
            }
        }
    }
}

bool AMiniGameState::ShotTarget(AUnit* unit, const Toshi::TVector3& position, UnitShotPosition shotPosition)
{
    bool hit = false;
    if (unit->IsDinosaur() == true)
    {
        bool zoomed = m_fScopeZoomLevel > 0.0f;
        AUnit* owner = GetOwner();
        unit->HurtUnit(zoomed ? 500.0f : 200.0f, static_cast<AUnit::UnitHurtType>(4), owner);
        hit = true;
    }
    return hit;
}

AMiniGameState::Target* AMiniGameState::AddTarget(ProxUnit& proxUnit)
{
    AUnit* unit = proxUnit.GetUnit();
    Target* target = 0;
    if (unit && IsValidTarget(unit))
    {
        target = FindTarget(unit);
        if (target)
        {
            target->m_fDistance = proxUnit.m_fDistance;
            UpdateTarget(target);
        }
        else
        {
            target = NewTargetPtr();
            if (target)
            {
                target->f54be70(proxUnit);
                m_oTargets.InsertTail(target);
                UpdateTarget(target);
            }
        }
    }
    return target;
}

AMiniGameState::Target* AMiniGameState::AddTarget(AUnit* unit)
{
    Toshi::TManagedPtr<AUnitProxy> proxy(unit->m_oProxy);
    return AddTarget(proxy);
}

AMiniGameState::Target* AMiniGameState::AddTarget(const Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    AUnit* unit = proxy.Get() == 0 ? 0 : proxy->m_pUnit;
    Target* target = 0;
    if (unit && IsValidTarget(unit))
    {
        target = FindTarget(unit);
        if (!target)
        {
            target = NewTargetPtr();
            if (target)
            {
                InitTargetFromUnitProxy(*target, proxy);
                m_oTargets.InsertTail(target);
            }
        }
        else
        {
            InitTargetFromUnitProxy(*target, proxy);
        }
    }
    return target;
}

void AMiniGameState::AddAllProxTargets()
{
    for (Toshi::TArray<ProxUnit>::Iterator it = m_aProxUnits.Begin(); it != m_aProxUnits.End(); ++it)
    {
        AddTarget(*it);
    }
}

AMiniGameState::Target* AMiniGameState::NearestTarget() const
{
    Target* nearest = 0;
    float distance;
    for (Toshi::TNodeList<Target>::Iterator it = m_oTargets.Begin(); it != Toshi::TNodeList<Target>::Iterator(m_oTargets.End()); ++it)
    {
        if (!nearest || it->m_fDistance < distance)
        {
            nearest = it.Get();
            distance = it->m_fDistance;
        }
    }
    return nearest;
}

void AMiniGameState::SetCurrentTarget(const Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    if (m_pCurrentTarget)
    {
        m_pCurrentTarget->m_bCurrent = false;
    }
    m_oCurrentTargetUnit = proxy;
    m_pCurrentTarget = AddTarget(m_oCurrentTargetUnit);
    if (m_pCurrentTarget)
    {
        m_pCurrentTarget->m_bCurrent = true;
    }
}

void AMiniGameState::SetCurrentTarget(Target* target)
{
    if (m_pCurrentTarget)
    {
        m_pCurrentTarget->m_bCurrent = false;
    }
    if (target)
    {
        bool valid = false;
        AUnit* unit = target->GetUnit();
        if (unit)
        {
            valid = IsValidTarget(unit);
        }
        if (valid)
        {
            m_oCurrentTargetUnit = target->m_oProxy;
            m_pCurrentTarget = target;
            target->m_bCurrent = true;
            UpdateTarget(target);
        }
    }
    else
    {
        m_oCurrentTargetUnit = 0;
        m_pCurrentTarget = 0;
    }
}

void AMiniGameState::UpdateTarget(Target* target)
{
    if (target)
    {
        int type = 0;
        AUnit* unit = target->GetUnit();
        if (unit && IsValidTarget(unit))
        {
            if (unit->IsDinosaur())
            {
                if (static_cast<AUnitDinosaur*>(unit)->IsCarnivore())
                {
                    type = 1;
                }
                else
                {
                    type = 2;
                }
            }
            else if (unit->IsVisitor())
            {
                type = 3;
            }
            else if (unit->IsBuilding())
            {
                type = 4;
            }
            target->m_iFrame = m_iTargetFrame;
            target->m_iType = type;
        }
    }
}

AMiniGameState::Target* AMiniGameState::FindTarget(AUnit* unit) const
{
    if (unit)
    {
        for (Toshi::TNodeList<Target>::Iterator it = m_oTargets.Begin(); it != Toshi::TNodeList<Target>::Iterator(m_oTargets.End()); ++it)
        {
            if (it->GetUnit() == unit)
            {
                return it.Get();
            }
        }
    }
    return 0;
}

void AMiniGameState::UpdateTargets()
{
    Imp_UpdateTargets();
    Toshi::TNodeList<Target>::Iterator it = m_oTargets.Begin();
    while (it != Toshi::TNodeList<Target>::Iterator(m_oTargets.End()))
    {
        if (m_iTargetFrame > it->m_iFrame)
        {
            Target* target = it.Get();
            ++it;
            DeleteTargetFromList(target);
        }
        else
        {
            it->m_bCurrent = false;
            ++it;
        }
    }
    SetCurrentTarget(m_oCurrentTargetUnit);
}

AMiniGameState::Target* AMiniGameState::NewTargetPtr()
{
    Target* target = 0;
    if (!m_oFreeTargets.IsEmpty())
    {
        target = m_oFreeTargets.RemoveHead();
        target->f54bed0();
    }
    return target;
}

AMiniGameState::UnitShotPosition AMiniGameState::GetShotInfo(Toshi::TVector3& position) const
{
    if (m_eShotPosition)
    {
        position = m_oShotPosition;
    }
    return m_eShotPosition;
}

void AMiniGameState::SetArrowTargetUnit(const Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    m_oArrowTargetUnit = proxy;
    m_iArrowTarget = 3;
}

Toshi::TArray<AMiniGameState::ProxUnit>& AMiniGameState::GetProxList()
{
    return m_aProxUnits;
}
