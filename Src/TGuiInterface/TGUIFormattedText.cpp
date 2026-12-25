// TGUIFormattedText accessors. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TGUICOLOUR_IMPLICIT_COPY
#include "TNewDelete.h"
#include "TGUIFormattedText.h"

namespace Toshi {

bool TGUIFormattedText::IsTemporaryString() const
{
    return m_bTemporaryString;
}

TNodeList<TGUIFormattedText::Segment>& TGUIFormattedText::GetSegments()
{
    return m_oSegments;
}

TGUIFormattedText::Segment::Segment(unsigned short arg0, unsigned short arg1, const TGUIColour& colour, const TGUIFont* font,
                                    const TPWString& text, TGUIAlignment alignment)
    : m_unk0C(arg0), m_unk0E(arg1), m_oColour(colour), m_pFont(font), m_oText(text), m_eAlignment(alignment)
{
}

} // namespace Toshi
