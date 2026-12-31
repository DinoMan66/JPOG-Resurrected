// AFollowCamera: the distances to the followed unit.
#include "AFollowCamera.h"
#include "AParkManager.h"
#include "AUnit.h"
#include "AUnitSelection.h"
#include "TMath.h"

float AFollowCamera::ConstMinDistance() const
{
    AUnit* unit = AParkManager::GetUnitSelection()->GetSelectedUnit();
    if (unit)
    {
        return unit->GetTrait(9);
    }
    return AWorldCamera::ConstMinDistance();
}

const ACamera& AFollowCamera::operator=(const ACamera& other)
{
    const ACamera& copy = AWorldCamera::operator=(other);
    SetFlag(static_cast<FLAGS>(0xC), false);
    SetFlag(static_cast<FLAGS>(0xD), false);
    SetDistance(GetDesiredDist(), true);
    return copy;
}

void AFollowCamera::LockHorizAngle(float minimum, float maximum, bool offset)
{
    if (offset)
    {
        SetFlag(static_cast<FLAGS>(0x14), true);
    }
    else
    {
        SetFlag(static_cast<FLAGS>(0x14), false);
    }
    m_bHorizAngleLocked = true;
    m_unk3D8 = minimum;
    m_unk3DC = maximum;
}

void AFollowCamera::SetFollowDistance()
{
    if (AParkManager::GetUnitSelection()->GetSelectedUnit())
    {
        float distance = GetDesiredDist();
        Toshi::TMath::Clip(distance, ConstMinDistance(), ConstMaxDistance());
        SetDistance(distance, true);
    }
}
