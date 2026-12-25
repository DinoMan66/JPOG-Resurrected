// AActiveUnit: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AFlock.h"
#include "AWallUnitNode.h"

extern AWallManager* g_8500a8;
#include "AUnitDinosaur.h"
#include "AParams.h"

AParam AActiveUnit::HasMusterTarget(const AParams&)
{
    return AParam(HasMusterTarget());
}

AParam AActiveUnit::JoinTargetFlock(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0)
    {
        return AParam(false);
    }
    return AParam(JoinFlock(*target));
}

AParam AActiveUnit::IsTargetTerritoryScriptRunning(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target == 0 || target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return AParam((static_cast<AActiveUnit*>(target)->m_uiActiveFlags & 0x10) ? true : false);
}

AParam AActiveUnit::LockTargetTerritoryBhvr(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target != 0 && target->IsActiveUnit() == true)
    {
        if (params.GetParam(0).GetBool() != true)
        {
            static_cast<AActiveUnit*>(target)->m_uiActiveFlags &= ~0x8;
        }
        else
        {
            static_cast<AActiveUnit*>(target)->m_uiActiveFlags |= 0x8;
        }
    }
    return AParam(true);
}

AParam AActiveUnit::IsTargetTerritoryAllowed(const AParams&)
{
    AUnit* target = GetTargetedUnit();
    if (target != 0)
    {
        if (target->IsDinosaur())
        {
            return AParam(static_cast<AActiveUnit*>(target)->IsTerritoryAllowed());
        }
    }
    return AParam(false);
}

AParam AActiveUnit::SetAutoLinkAnimOffTarget(const AParams& params)
{
    AUnit* target = GetTargetedUnit();
    if (target && target->IsA(AVisibleUnit::m_sClass) == true)
    {
        AAnimatableObject* animatable = static_cast<AVisibleUnit*>(target)->GetAnimatableObject();
        if (animatable)
        {
            return AParam(animatable->SetAutoLinkOff(static_cast<OBJECT_ANIM_STATES>(f4a6600(params.GetParam(0).GetString())), params.GetParam(1).GetString(), params.GetParam(2).GetBool()));
        }
    }
    return AParam(false);
}

AParam AActiveUnit::SetInterpolationTarget(const AParams& params)
{
    if (!m_oTargetedUnit.IsValid())
    {
        return AParam(false);
    }
    AUnit* target = m_oTargetedUnit.Get()->m_pUnit;
    if (target == 0)
    {
        return AParam(false);
    }
    if (target->IsActiveUnit() != true)
    {
        return AParam(false);
    }
    return static_cast<AActiveUnit*>(target)->SetInterpolation(params);
}

AParam AActiveUnit::SetDispInjured(const AParams& params)
{
    // the first parameter chooses between this unit and its target
    AUnit* unit = this;
    if (params.GetParam(0).GetBool())
    {
        unit = GetTargetedUnit();
    }
    if (unit && unit->IsActiveUnit() == true)
    {
        if (params.GetParam(1).GetBool() != true)
        {
            static_cast<AActiveUnit*>(unit)->m_uiActiveFlags &= ~0x80000;
        }
        else
        {
            static_cast<AActiveUnit*>(unit)->m_uiActiveFlags |= 0x80000;
        }
    }
    return AParam(true);
}
