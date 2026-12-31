// TGUIFormattedText accessors. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TGUICOLOUR_IMPLICIT_COPY
#include "TNewDelete.h"
#include "TGUIFormattedText.h"

namespace Toshi {

TGUIFormattedText::Segment::Segment(unsigned short width, unsigned short height, const TGUIColour& colour, const TGUIFont* font,
                                    const TPWString& text, TGUIAlignment alignment)
    : m_usWidth(width), m_usHeight(height), m_oColour(colour), m_pFont(font), m_oText(text), m_eAlignment(alignment)
{
}

} // namespace Toshi
