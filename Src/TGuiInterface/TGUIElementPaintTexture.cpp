// TGUIElement::PaintTextureSection (Paint calls it out of line, TU-split rule).
#define TGUIINTERFACE_EXPORTS
#include "TGUIDisplayContext.h"
#include "TGUIElement.h"
#include "TGUIRectangle.h"
#include "TGUITextureSection.h"

namespace Toshi {

// A section that is not filled keeps its own size and is aligned in the rectangle; a quarter turn swaps its sides
void TGUIElement::PaintTextureSection(TGUIDisplayContext* context, const TGUITextureSection* section, const TGUIRectangle* rect,
                                      const TGUIColour& colour) const
{
    int x = rect->m_iX;
    int y = rect->m_iY;
    int width = rect->m_iWidth;
    int height = rect->m_iHeight;
    int sectionWidth;
    int sectionHeight;
    int rotation = section->GetRotation();
    if (rotation == 0 || rotation == 2) {
        sectionWidth = section->GetWidth();
        sectionHeight = section->GetHeight();
    } else {
        sectionHeight = section->GetWidth();
        sectionWidth = section->GetHeight();
    }
    TGUIAlignment horizontal;
    if (m_eFillX == FILL_NONE) {
        horizontal = TGUIAlignment_Unknown1;
        switch (m_eAlignX) {
        case TGUIAlignment_Unknown2:
            x += width - sectionWidth;
            break;
        case TGUIAlignment_Unknown1:
            break;
        default:
            x += (width - sectionWidth) / 2;
            break;
        }
        width = sectionWidth;
    } else if (m_eFillX == FILL_REPEAT) {
        horizontal = m_eAlignX;
    } else {
        horizontal = TGUIAlignment_Unknown3;
    }
    TGUIAlignment vertical;
    if (m_eFillY == FILL_NONE) {
        vertical = TGUIAlignment_Unknown1;
        switch (m_eAlignY) {
        case TGUIAlignment_Unknown2:
            y += height - sectionHeight;
            break;
        case TGUIAlignment_Unknown1:
            break;
        default:
            y += (height - sectionHeight) / 2;
            break;
        }
        height = sectionHeight;
    } else if (m_eFillY == FILL_REPEAT) {
        vertical = m_eAlignY;
    } else {
        vertical = TGUIAlignment_Unknown3;
    }
    context->DrawTextureSection(section, colour, x, y, width, height, horizontal, vertical);
}

} // namespace Toshi
