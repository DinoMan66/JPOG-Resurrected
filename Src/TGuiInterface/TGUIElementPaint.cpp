// TGUIElement: painting (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIElement.h"
#include "TGUIDisplayContext.h"
#include "TGUIFont.h"
#include "TGUIRectangle.h"
#include "TGUITextureSection.h"
#include "PPropertyValue.h"

namespace Toshi {

// Draws the texture or the text.  A parameter of the style can stand in for either
void TGUIElement::Paint(TGUIDisplayContext* context, const PPropertyValue* values, const TGUIRectangle* rect) const
{
    switch (m_eType) {
    case ELEMENT_TEXTURE: {
        const TGUITextureSection* section;
        if (m_iParameter > 0 && values[m_iParameter - 1].IsDefined()) {
            section = (const TGUITextureSection*)values[m_iParameter - 1].GetTObject();
        } else {
            section = m_pTextureSection;
        }
        if (section != 0) {
            PaintTextureSection(context, section, rect, m_oColour);
        }
        break;
    }
    case ELEMENT_TEXT: {
        TLString text;
        TGUIRectangle box = *rect;
        if (m_iParameter > 0 && values[m_iParameter - 1].IsDefined()) {
            text = values[m_iParameter - 1].GetTLString();
        } else {
            text = Label();
        }
        if (m_pFont != 0) {
            m_pFont->GetStringDimensions(*text, box.m_iWidth, box.m_iHeight);
            if (m_eAlignX == 2) {
                box.m_iX = rect->GetX() - box.m_iWidth + rect->GetWidth();
            } else if (m_eAlignX == 1) {
                box.m_iX = rect->GetX();
            } else {
                box.m_iX = (rect->GetWidth() - box.m_iWidth) / 2 + rect->GetX();
            }
            if (m_eAlignY == 2) {
                box.m_iY = rect->GetY() - box.m_iHeight + rect->GetHeight();
            } else if (m_eAlignY == 1) {
                box.m_iY = rect->GetY();
            } else {
                box.m_iY = (rect->GetHeight() - box.m_iHeight) / 2 + rect->GetY();
            }
            context->DrawLabel(&box, m_pFont, m_oColour, text);
        }
        break;
    }
    }
}

} // namespace Toshi
