// AMinimap: creating its textures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMinimap.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TSystem.h"

bool AMinimap::Init()
{
    CreateTexture();
    m_pPositionTexture = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(Toshi::TSystem::GetCStringPool()->Get("minimap_pos"));
    SetVisible(true);
    return true;
}
