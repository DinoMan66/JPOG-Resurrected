// Arrays of GUI objects: like TGUINew and TGUIDelete they come from the GUI's own memory pile when it is enabled.
// name: guess (the two instances in TGuiInterface.dll, 0x20FC0 and 0x20EE0, are not exported)
#ifndef TGUIARRAYMEMORY_H
#define TGUIARRAYMEMORY_H
#include "TGUIMemory.h"

namespace Toshi {

template <class T>
T* __stdcall TGUINewArray(unsigned int count)
{
    if (TGUIMemory::ms_bAllocUsePile) {
        T* objects = static_cast<T*>(TGUINew(count * sizeof(T)));
        for (unsigned int i = 0; i < count; i++) {
            new (&objects[i]) T;
        }
        return objects;
    }
    return new T[count];
}

// Memory from the pile is released with the pile
template <class T>
inline void TGUIDeleteArray(T* objects)
{
    if (!TGUIMemory::ms_oMemoryPile.RawIsInside(objects)) {
        delete[] objects;
    }
}

} // namespace Toshi
#endif
