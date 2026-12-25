// AWallUnitNode: one post of a fence or wall.
#include "AWallUnitNode.h"
#include "TNewDelete.h"
#include "AUnit.h"
#include "TMath.h"

void AWallUnitNode::SetFlag(unsigned int flag, bool set)
{
    if (set != true)
    {
        m_uiFlags &= ~flag;
    }
    else
    {
        m_uiFlags |= flag;
    }
}

void AWallUnitNode::UpgradeNode(bool upgrade)
{
    if (m_pAddonUnit)
    {
        UpgradeAsAddon(upgrade);
    }
    else
    {
        UpgradeAsNonAddon(upgrade);
    }
}

void AWallUnitNode::SetHealth(float health)
{
    if (m_pUnit != 0)
    {
        if (health <= 0.0f)
        {
            health = 0.0f;
        }
        m_pUnit->SetVar(11, health);
    }
}

float AWallUnitNode::GetHealth() const
{
    if (m_pUnit != 0)
    {
        return m_pUnit->GetVar(11);
    }
    return Toshi::TMath::MAXFLOAT;
}

// Each of the low eight flag bits marks one open side.
int AWallUnitNode::GetNumExits() const
{
    int exits = 0;
    if ((m_uiFlags & 0x01) != 0)
    {
        exits++;
    }
    if ((m_uiFlags & 0x02) != 0)
    {
        exits++;
    }
    if ((m_uiFlags & 0x04) != 0)
    {
        exits++;
    }
    if ((m_uiFlags & 0x08) != 0)
    {
        exits++;
    }
    if ((m_uiFlags & 0x10) != 0)
    {
        exits++;
    }
    if ((m_uiFlags & 0x20) != 0)
    {
        exits++;
    }
    if ((m_uiFlags & 0x40) != 0)
    {
        exits++;
    }
    if ((m_uiFlags & 0x80) != 0)
    {
        exits++;
    }
    return exits;
}
