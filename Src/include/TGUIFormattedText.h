// Toshi::TGUIFormattedText (TGuiInterface.dll): a string already split into lines/segments by TGUIFont::BreakString,
// ready for TGUIDisplayContext::DrawFormattedText. Only the accessors are written so far.
#ifndef TGUIFORMATTEDTEXT_H
#define TGUIFORMATTEDTEXT_H
#include "TGUIAPI.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TGUIAlignment.h"
#include "TGUIColour.h"

namespace Toshi {

class TGUIFont;

class TGUI_API TGUIFormattedText
{
public:
    // 0x20 bytes: the list destructor (0xa820) deletes each one through its deleting destructor (0xa420),
    // which releases the pooled wide string at +0x18
    class TGUI_API Segment : public TNodeList<Segment>::TNode
    {
    public:
        Segment(unsigned short arg0, unsigned short arg1, const TGUIColour& colour, const TGUIFont* font, const TPWString& text,
                TGUIAlignment alignment);
        ~Segment() {}

        /* 0x0C */ unsigned short m_unk0C;
        /* 0x0E */ unsigned short m_unk0E;
        /* 0x10 */ TGUIColour m_oColour;
        /* 0x14 */ const TGUIFont* m_pFont;
        /* 0x18 */ TPWString m_oText;
        /* 0x1C */ TGUIAlignment m_eAlignment;
    };

    TGUIFormattedText(bool temporary = false) { m_bTemporaryString = temporary; }     // inline: TGUITextComponent::BuildCache
    void SetTemporaryString(bool temporary) { m_bTemporaryString = temporary; }
    bool IsTemporaryString() const;
    TNodeList<Segment>& GetSegments();

private:
    TNodeList<Segment> m_oSegments;     // +0x00
    bool m_bTemporaryString;            // +0x10
};

} // namespace Toshi
#endif
