// TGUIFont: how a text is split into lines, by the European and by the Japanese rules. Apart from the other members, which
// these call out of line (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#define TGUICOLOUR_IMPLICIT_COPY
#define TGUIFORMATTEDTEXT_SEGMENT_INLINED
#include <wchar.h>
#include "TNewDelete.h"
#include "TGUIFont.h"
#include "TGUIFontGlyph.h"
#include "TGUIFormattedText.h"
#include "TKeyHashMap.h"
#include "TLString.h"
#include "TMath.h"
#include "TSystem.h"

namespace Toshi {

// A line ends between two words. Without a text only the size is worked out.
void TGUIFont::BreakStringEuropean(const TWString& string, TGUIFormattedText* text, TGUIAlignment alignment, const TGUIColour& colour,
                                   int& width, int& height, int maxWidth, int maxHeight) const
{
    int lineHeight = m_iFontHeight;
    int lineStart = 0;
    int position = 0;
    int totalHeight = 0;
    int lineWidth = 0;
    int widestLine = 0;
    TGUIFontGlyph* space = 0;
    m_oGlyphMap.Find(' ', space);
    int spaceWidth = space->GetWidth();
    TWStringPool* pool = TSystem::GetWStringPool();
    TSystem::GetLocale();
    unsigned short character;
    while (position < string.Length()) {
        int spaceCount = 0;
        while (iswspace(character = string[position]) && character != '\n' && position != string.Length()) {
            spaceCount++;
            position++;
        }
        int wordStart = position;
        int wordLength = 0;
        int wordWidth = 0;
        while (!iswspace(character = string[position]) && character != '\n' && position != string.Length()) {
            int characterWidth = 0;
            int characterHeight = 0;
            GetCharacterDimensions(character, characterWidth, characterHeight);
            wordLength++;
            wordWidth += characterWidth + m_iSpacing;
            position++;
        }
        if (lineWidth > 0 && lineWidth + spaceCount * spaceWidth + wordWidth > maxWidth && maxWidth >= 0) {
            // The word goes to the next line
            if (text != 0) {
                text->GetSegments().InsertTail(new TGUIFormattedText::Segment(
                    lineWidth, lineHeight, colour, this, pool->Get(string.Mid(lineStart, wordStart - lineStart - spaceCount)), alignment));
            }
            totalHeight += lineHeight;
            widestLine = TMath::Max(widestLine, lineWidth);
            lineHeight = m_iFontHeight;
            lineWidth = wordWidth;
            lineStart = wordStart;
        } else {
            lineWidth += spaceCount * spaceWidth + wordWidth;
            if (character == '\n') {
                if (text != 0) {
                    text->GetSegments().InsertTail(new TGUIFormattedText::Segment(
                        lineWidth, lineHeight, colour, this, pool->Get(string.Mid(lineStart, wordStart - lineStart + wordLength)), alignment));
                }
                totalHeight += lineHeight;
                widestLine = TMath::Max(widestLine, lineWidth);
                lineHeight = m_iFontHeight;
                lineStart = wordStart + wordLength;
                position++;
                lineWidth = 0;
            }
        }
    }
    if (lineStart < position) {
        if (text != 0) {
            text->GetSegments().InsertTail(new TGUIFormattedText::Segment(
                lineWidth, lineHeight, colour, this, pool->Get(string.Mid(lineStart, position - lineStart)), alignment));
        }
        totalHeight += lineHeight;
        widestLine = TMath::Max(widestLine, lineWidth);
    }
    width = widestLine;
    height = totalHeight;
}

// A line may end after any character, apart from those that may not start or end one
void TGUIFont::BreakStringJapanese(const TWString& string, TGUIFormattedText* text, TGUIAlignment alignment, const TGUIColour& colour,
                                   int& width, int& height, int maxWidth, int maxHeight) const
{
    int lineHeight = m_iFontHeight;
    int lineStart = 0;
    int position = 0;
    int totalHeight = 0;
    int lineWidth = 0;
    int widestLine = 0;
    TWStringPool* pool = TSystem::GetWStringPool();
    int characterWidth = 0;
    int characterHeight = 0;
    TSystem::GetLocale();
    while (position < string.Length()) {
        unsigned short character = string[position];
        GetCharacterDimensions(character, characterWidth, characterHeight);
        lineWidth += characterWidth + m_iSpacing;
        if (lineWidth >= maxWidth && maxWidth >= characterWidth + m_iSpacing) {
            // Goes back to the last place where the line may end
            while (position > lineStart) {
                lineWidth -= characterWidth + m_iSpacing;
                position--;
                bool atLineStart = position <= lineStart;
                if ((atLineStart || !ms_oJpnNoPreBreakTable.Contains(character))
                    && (atLineStart || !ms_oJpnNoPostBreakTable.Contains(string[position]))) {
                    position++;
                    if (text != 0) {
                        text->GetSegments().InsertTail(new TGUIFormattedText::Segment(
                            lineWidth, lineHeight, colour, this, pool->Get(string.Mid(lineStart, position - lineStart)), alignment));
                    }
                    totalHeight += lineHeight;
                    widestLine = TMath::Max(widestLine, lineWidth);
                    lineHeight = m_iFontHeight;
                    lineWidth = characterWidth + m_iSpacing;
                    lineStart = position;
                    break;
                }
                character = string[position];
                GetCharacterDimensions(character, characterWidth, characterHeight);
            }
        } else if (character == '\n') {
            if (text != 0) {
                text->GetSegments().InsertTail(new TGUIFormattedText::Segment(
                    lineWidth, lineHeight, colour, this, pool->Get(string.Mid(lineStart, position - lineStart)), alignment));
            }
            totalHeight += lineHeight;
            widestLine = TMath::Max(widestLine, lineWidth);
            lineHeight = m_iFontHeight;
            lineStart = position + 1;
            lineWidth = 0;
        }
        position++;
    }
    if (lineStart < position) {
        if (text != 0) {
            text->GetSegments().InsertTail(new TGUIFormattedText::Segment(
                lineWidth, lineHeight, colour, this, pool->Get(string.Mid(lineStart, position - lineStart)), alignment));
        }
        totalHeight += lineHeight;
        widestLine = TMath::Max(widestLine, lineWidth);
    }
    width = widestLine;
    height = totalHeight;
}

} // namespace Toshi
