// Toshi::TGUIFont: the texture list is rebuilt from the glyphs that are left.
#include "TNewDelete.h"
#include "TGUIFont.h"
#include "TGUIFontGlyph.h"

namespace Toshi {

void TGUIFont::CleanupTextures()
{
    m_oTextures.Clear();
    for (TNodeList<TGUITextureSection>::Iterator it = m_oGlyphs.Begin(); it != m_oGlyphs.End(); ++it)
    {
        if (!m_oTextures.FindUnsorted(it->GetTexture()).IsValid())
        {
            m_oTextures.Add(it->GetTexture());
        }
    }
}

} // namespace Toshi
