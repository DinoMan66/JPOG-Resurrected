// AWallUnitNode: placing a post and its health.
#include "AWallUnitNode.h"
#include "AParticles.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitTraits.h"
#include "TMath.h"

AWallUnitNode::AWallUnitNode()
{
    m_pUnit = 0;
    m_oPosition = Toshi::TVector3::VEC_ZERO;
    m_oFacing = Toshi::TVector3::VEC_POSX;
    m_eType = static_cast<WALLTYPE>(1);
    m_eDir = static_cast<eWallDirEnum>(0);
    m_pAddonUnit = 0;
    m_uiFlags = g_d52e10 << 11;
    SetElectric(true);
}

void AWallUnitNode::Init()
{
    m_pUnit = 0;
    m_oPosition = Toshi::TVector3::VEC_ZERO;
    m_oFacing = Toshi::TVector3::VEC_POSX;
    m_eType = static_cast<WALLTYPE>(1);
    m_eDir = static_cast<eWallDirEnum>(0);
    m_pAddonUnit = 0;
    m_uiFlags = g_d52e10 << 11;
    SetElectric(true);
}

AUnit* AWallUnitNode::GetWallUnit()
{
    if (m_pUnit)
    {
        return m_pUnit;
    }
    // Four types for each of the three wall sizes; the unit of a size is shared.
    if (m_eType < 12)
    {
        if (m_eType < 4)
        {
            sm_pPT1Unit->SetPosition(m_oPosition);
            sm_pPT1Unit->SetFacing(m_oFacing);
            return sm_pPT1Unit;
        }
        if (m_eType < 8)
        {
            sm_pPT2Unit->SetPosition(m_oPosition);
            sm_pPT2Unit->SetFacing(m_oFacing);
            return sm_pPT2Unit;
        }
        sm_pPT3Unit->SetPosition(m_oPosition);
        sm_pPT3Unit->SetFacing(m_oFacing);
        return sm_pPT3Unit;
    }
    return 0;
}

void AWallUnitNode::SetPosition(const Toshi::TVector3& position)
{
    m_oPosition = position;
    if (m_pUnit)
    {
        m_pUnit->SetPosition(position);
    }
    AWallManager::GetWallManager()->SetRenderBufDirty(static_cast<int>(position.x), static_cast<int>(position.z));
}

void AWallUnitNode::SetFacing(const Toshi::TVector3& facing)
{
    if (facing.z > 0.5f)
    {
        m_eDir = static_cast<eWallDirEnum>(0);
    }
    else if (facing.z < -0.5f)
    {
        m_eDir = static_cast<eWallDirEnum>(4);
    }
    else if (facing.x > 0.5f)
    {
        m_eDir = static_cast<eWallDirEnum>(6);
    }
    else
    {
        m_eDir = static_cast<eWallDirEnum>(2);
    }
    m_oFacing = facing;
    if (m_pUnit)
    {
        m_pUnit->SetFacing(m_oFacing);
    }
}

float AWallUnitNode::GetHealthRatio() const
{
    if (m_pUnit)
    {
        float maximum;
        const char* trait = AUnitTraits::GetTraitString(0);
        m_pUnit->GetTypeInfo()->GetUnitAttribute(maximum, "Traits", trait);
        float ratio = m_pUnit->GetVar(11) / maximum;
        Toshi::TMath::Clip(ratio, 0.0f, 1.0f);
        return ratio;
    }
    return 1.0f;
}

void AWallUnitNode::DecrHealth(float amount)
{
    if (m_pUnit)
    {
        float health = m_pUnit->GetVar(11) - amount;
        m_pUnit->SetVar(11, health > 0.0f ? health : 0.0f);
    }
}
