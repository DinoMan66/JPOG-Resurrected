// TGUIElement::Paint: draws the texture section or the text of an element.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_LSTRING_DELETE_INLINED
#define TGUICOLOUR_MODULATE_INLINED
#include "PPropertyValue.h"
#include "TGUIDisplayContext.h"
#include "TGUIElement.h"
#include "TGUIFont.h"
#include "TGUIRectangle.h"
#include "TGUITextureSection.h"

namespace Toshi {

// The colour is multiplied with the element's own. The second rectangle is added to the first for a texture section and is
// the clipping rectangle of a text
void TGUIElement::Paint(TGUIDisplayContext* context, const PPropertyValue* values, const TGUIRectangle* rect, const TGUIRectangle* clip,
                        const TGUIColour& colour) const
{
    if (m_eType == ELEMENT_TEXTURE) {
        const TGUITextureSection* section;
        if (m_iParameter > 0 && values[m_iParameter - 1].IsDefined()) {
            section = static_cast<TGUITextureSection*>(values[m_iParameter - 1].GetTObject());
        } else {
            section = m_pTextureSection;
        }
        if (section != 0) {
            TGUIRectangle area(rect->GetX() + clip->GetX(), rect->GetY() + clip->GetY(), rect->GetWidth() + clip->GetWidth(),
                               rect->GetHeight() + clip->GetHeight());
            TGUIColour sectionColour(m_oColour.GetRed(), m_oColour.GetGreen(), m_oColour.GetBlue(), m_oColour.GetAlpha());
            sectionColour *= colour;
            PaintTextureSection(context, section, &area, sectionColour);
        }
    } else if (m_eType == ELEMENT_TEXT) {
        TGUIRectangle area(*rect);
        TLString text;
        if (m_iParameter > 0 && values[m_iParameter - 1].IsDefined()) {
            text = values[m_iParameter - 1].GetTLString();
        } else {
            text = Label();
        }
        if (m_pFont != 0) {
            m_pFont->GetStringDimensions(*text, area.m_iWidth, area.m_iHeight);
            switch (m_eAlignX) {
            case TGUIAlignment_Unknown2:
                area.m_iX = rect->m_iX - area.m_iWidth + rect->m_iWidth;
                break;
            case TGUIAlignment_Unknown1:
                area.m_iX = rect->m_iX;
                break;
            default:
                area.m_iX = rect->m_iX + (rect->m_iWidth - area.m_iWidth) / 2;
                break;
            }
            switch (m_eAlignY) {
            case TGUIAlignment_Unknown2:
                area.m_iY = rect->m_iY - area.m_iHeight + rect->m_iHeight;
                break;
            case TGUIAlignment_Unknown1:
                area.m_iY = rect->m_iY;
                break;
            default:
                area.m_iY = rect->m_iY + (rect->m_iHeight - area.m_iHeight) / 2;
                break;
            }
            TGUIColour textColour(m_oColour.GetRed(), m_oColour.GetGreen(), m_oColour.GetBlue(), m_oColour.GetAlpha());
            textColour *= colour;
            context->DrawLabel(&area, m_pFont, textColour, text, clip);
        }
    }
}

} // namespace Toshi
