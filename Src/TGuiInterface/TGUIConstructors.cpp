// The default constructors of TGUILayoutManager and TGUITextureSection, and the destructor of the latter. They live in a file of their own so that
// CreateObject/CreateObjectInPlace call them out of line, as the original does (MATCHING_NOTES "TU-split rule").
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUILayoutManager.h"
#include "TGUITextureSection.h"

namespace Toshi {

TGUILayoutManager::TGUILayoutManager()
    : m_pInterface(0), m_pLayoutInfo(0)
{
}

// An empty section: no texture (-1), no name, a zero rectangle, not rotated, wrapped or mirrored
TGUITextureSection::TGUITextureSection() : m_sTexture(-1)
{
    m_usX = 0;
    m_usY = 0;
    m_usWidth = 0;
    m_usHeight = 0;
    m_ucRotation = 0;
    m_bWrap = false;
    m_bMirrorX = false;
    m_bMirrorY = false;
}

TGUITextureSection::~TGUITextureSection()
{
}

} // namespace Toshi
