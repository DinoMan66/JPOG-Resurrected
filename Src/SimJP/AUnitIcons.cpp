// AUnitIcons: the icon textures of the unit types.
#include "AUnitIcons.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootTask.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern AUnitIconAnim g_8b7d58[];                                    // the animations

extern const char* g_83da60[AUnitIcons::NUM_ICONS];                  // the names of the icon textures
extern Toshi::TGUITextureSection* g_8b7ce0[AUnitIcons::NUM_ICONS];   // the icon textures
extern Toshi::TListener<AUnitIcons, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> g_8b7d40;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitIcons)

bool AUnitIcons::Serialise(ASaveData& saveData)
{
    return true;
}

bool AUnitIcons::Create()
{
    CreateIcons();
    return true;
}

// Looks up the texture of every icon by name (an empty name has none) and draws the icons whenever the screen is painted
void AUnitIcons::CreateIcons()
{
    Toshi::TGUIInterface* guiInterface = g_oApplication.GetRootTask()->GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (int i = 0; i < NUM_ICONS; i++)
    {
        const char* name = g_83da60[i];
        if (*name == 0)
        {
            g_8b7ce0[i] = 0;
        }
        else
        {
            g_8b7ce0[i] = guiInterface->FindTextureSection(pool->Get(name));
        }
    }
    g_8b7d40.Connect(g_oApplication.GetRootTask()->GetGUISystem()->GetScreen()->GetPaintEmitter(), 0, RenderIcons, 0);
}

bool AUnitIcons::SetupDefaultAnims()
{
    g_8b7d58[0].m_ucNumFrames = 0;
    g_8b7d58[0].m_piIconIDs = 0;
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
        sm_fFlags |= 1;
    else
        sm_fFlags &= ~1;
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
