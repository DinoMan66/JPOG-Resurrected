// AUnitIcons: the icon textures of the unit types.
#include "AUnitIcons.h"
#include "TNewDelete.h"

extern bool g_8b7d58;
extern int g_8b7d5c;

extern unsigned int g_84c3c0;

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitIcons)

bool AUnitIcons::Serialise(ASaveData& saveData)
{
    return true;
}

bool AUnitIcons::Create()
{
    CreateIcons();
    return true;
}

void AUnitIcons::CreateIcons()
{
}

bool __stdcall AUnitIcons::GetShowInfoMode()
{
    return (g_84c3c0 & 1) != 0;
}

bool AUnitIcons::SetupDefaultAnims()
{
    g_8b7d58 = false;
    g_8b7d5c = 0;
    return true;
}

void AUnitIcons::RemoveIcon(AUnit* unit)
{
    RemoveIcon(unit->GetUID());
}

bool AUnitIcons::AddIcon(AUnit* unit, bool visible)
{
    return AddIcon(unit->GetUID(), visible);
}

bool AUnitIcons::IsAnimated(AUnitIconNode& node)
{
    if (node.m_uiFlags & 4)
        return true;
    return false;
}

bool AUnitIcons::SetIconShowInfoMode(AUnitIconNode& node, bool show)
{
    if (show)
        node.m_uiFlags |= 2;
    else
        node.m_uiFlags &= ~2;
    return true;
}

void AUnitIcons::SetShowInfoMode(bool show)
{
    if (show == true)
        g_84c3c0 |= 1;
    else
        g_84c3c0 &= ~1;
}

bool AUnitIcons::SetAnimColor(AUnitAnimIconNode& node, Toshi::TGUIColour& colour)
{
    node.m_oColour = colour;
    return true;
}

bool AUnitIcons::SetAnimSpeed(AUnitAnimIconNode& node, float speed)
{
    node.m_unk28 = node.m_unk24 = 1.0f / speed;
    return true;
}
