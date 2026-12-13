// AWallUnitNode: one post of a fence or wall.
#include "AWallUnitNode.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AWallUnitNode)

bool AWallUnitNode::HasBeenChecked() const
{
    return (m_uiFlags & 0x200) != 0;
}

void AWallUnitNode::SetChecked(bool checked)
{
    SetFlag(0x200, checked);
}

eWallDirEnum AWallUnitNode::GetDir()
{
    return m_eDir;
}

bool AWallUnitNode::IsElectric()
{
    return (m_uiFlags & 0x100) != 0;
}

void AWallUnitNode::SetElectric(bool electric)
{
    SetFlag(0x100, electric);
}

unsigned char AWallUnitNode::GetFlareID()
{
    return static_cast<unsigned char>(m_uiFlags >> 11);
}

void AWallUnitNode::SetFlareID(unsigned char id)
{
    m_uiFlags = (m_uiFlags & 0xfff807ff) | (id << 11);
}

unsigned char AWallUnitNode::GetExits() const
{
    return static_cast<unsigned char>(m_uiFlags);
}

void AWallUnitNode::DelExits(unsigned char exits)
{
    m_uiFlags &= ~exits;
}

void AWallUnitNode::AddExits(unsigned char exits)
{
    m_uiFlags |= exits;
}

void AWallUnitNode::SetExits(unsigned char exits)
{
    m_uiFlags = (m_uiFlags & 0xffffff00) | exits;
}

bool AWallUnitNode::IsBroken()
{
    return (m_uiFlags & 0x400) != 0;
}

void AWallUnitNode::SetBroken(bool broken)
{
    SetFlag(0x400, broken);
}

WALLTYPE AWallUnitNode::GetType()
{
    return m_eType;
}

const Toshi::TVector3& AWallUnitNode::GetFacing() const
{
    return m_oFacing;
}

const Toshi::TVector3& AWallUnitNode::GetPosition() const
{
    return m_oPosition;
}

AUnitBuilding* AWallUnitNode::GetAddonUnit()
{
    return m_pAddonUnit;
}

bool AWallUnitNode::IsAddon() const
{
    return m_pAddonUnit != 0;
}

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
