// Toshi::TGUIAlignment - how a GUI element is aligned inside its rectangle (TGuiInterface.dll).
#ifndef TGUIALIGNMENT_H
#define TGUIALIGNMENT_H

namespace Toshi {

enum TGUIAlignment
{
    TGUIAlignment_Unknown0 = 0,  // centred (TGUIElement::Paint). Placeholder names: the real enumerators are not recovered
    TGUIAlignment_Unknown1 = 1,  // left or top
    TGUIAlignment_Unknown2 = 2,  // right or bottom
    TGUIAlignment_Unknown3 = 3   // stretched over the whole size
};

} // namespace Toshi
#endif
