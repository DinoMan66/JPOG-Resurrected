// Toshi::TGUIMemory (TGuiInterface.dll): its only exported function is the compiler-generated operator=;
// it holds the GUI's memory pile.
#ifndef TGUIMEMORY_H
#define TGUIMEMORY_H
#include <stddef.h>
#include "TGUIAPI.h"
#include "TPile.h"
#include "TMemory.h"

namespace Toshi {

class TGUI_API TGUIMemory
{
public:
    static TPile ms_oMemoryPile;            // the GUI's own memory pile
    static bool ms_bAllocUsePile;           // TGUINew allocates from ms_oMemoryPile when set
};

// Allocation and release for GUI objects (components, ...): they come from the GUI's own memory pile
// when it is enabled. TGUISetUseMemoryPile switches that on.
TGUI_API void* __stdcall TGUINew(unsigned int size);
TGUI_API void __stdcall TGUIDelete(void* memory);
TGUI_API void __stdcall TGUISetUseMemoryPile(bool use);

} // namespace Toshi
#endif
