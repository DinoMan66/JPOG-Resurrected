// TGUIFont::InitialiseStatic: the property sets, the names of the font properties and the Japanese line break tables.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIFont.h"
#include "TSystem.h"

namespace Toshi {

// The characters that may not start a line: closing brackets and punctuation, small kana and the iteration marks.
// name: guess
static unsigned short s_aJpnNoPreBreakCharacters[] = {
    0x0021, 0x0029, 0x002C, 0x002E, 0x003A, 0x003B, 0x003F, 0x005D, 0x007D, 0xFF0C, 0xFF0E, 0xFF1A, 0xFF1B, 0xFF1F, 0xFF01,
    0xFF09, 0x3015, 0xFF3D, 0xFF5D, 0x3009, 0x300B, 0x300D, 0x300F, 0x3011, 0xFF61, 0xFF63, 0xFF64, 0xFF65, 0xFF66, 0xFF67,
    0xFF68, 0xFF69, 0xFF6A, 0xFF6B, 0xFF6C, 0xFF6D, 0xFF6E, 0xFF6F, 0xFF9E, 0xFF9F, 0x3000, 0x3001, 0x3002, 0x30FB, 0x309B,
    0x309C, 0x30FD, 0x30FE, 0x309D, 0x309E, 0x3041, 0x3043, 0x3045, 0x3047, 0x3049, 0x3063, 0x3083, 0x3085, 0x3087, 0x308E,
    0x3092, 0x30A1, 0x30A3, 0x30A5, 0x30A7, 0x30A9, 0x30C3, 0x30E3, 0x30E5, 0x30E7, 0x30EE, 0x30F2, 0x30F5, 0x30F6
};

// The characters that may not end a line: opening brackets.  name: guess
static unsigned short s_aJpnNoPostBreakCharacters[] = {
    0x0028, 0x005B, 0x007B, 0xFF08, 0x3014, 0xFF3B, 0xFF5B, 0x3008, 0x300A, 0x300C, 0x300E, 0x3010
};

TPCString TGUIFont::str_xpos;
TPCString TGUIFont::str_ypos;

void __stdcall TGUIFont::InitialiseStatic()
{
    ms_oPropertySet = new TArray<TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>;
    TCStringPool* pool = TSystem::GetCStringPool();
    str_name = pool->Get("name");
    str_texture = pool->Get("texture");
    str_glyph = pool->Get("glyph");
    str_spacing = pool->Get("spacing");
    str_xpos = pool->Get("xpos");
    str_ypos = pool->Get("ypos");
    str_width = pool->Get("width");
    str_height = pool->Get("height");
    str_kernleft = pool->Get("kernleft");
    str_kernright = pool->Get("kernright");
    for (int i = 0; i < sizeof(s_aJpnNoPreBreakCharacters) / sizeof(unsigned short); i++) {
        ms_oJpnNoPreBreakTable.Insert(s_aJpnNoPreBreakCharacters[i], false);
    }
    for (int j = 0; j < sizeof(s_aJpnNoPostBreakCharacters) / sizeof(unsigned short); j++) {
        ms_oJpnNoPostBreakTable.Insert(s_aJpnNoPostBreakCharacters[j], false);
    }
}

} // namespace Toshi
