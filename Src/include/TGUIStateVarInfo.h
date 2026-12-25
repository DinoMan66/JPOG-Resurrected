// Toshi::TGUIStateVarInfo (TGuiInterface.dll): one state variable of a widget class, kept by
// TGUIWidgetInfo in a sorted array. 8 bytes; the destructor only releases the name.
#ifndef TGUISTATEVARINFO_H
#define TGUISTATEVARINFO_H
#include "TGUIAPI.h"
#include "TPString.h"

namespace Toshi {

class TGUIStateVarInfo
{
public:
    struct Comparator;      // orders the variables in TGUIWidgetInfo's set

    TGUIStateVarInfo() {}
    TGUIStateVarInfo(const TPCString& name, unsigned int stateBits) : m_oName(name), m_uiStateBits(stateBits) {}

    TPCString m_oName;      // +0x00
    unsigned int m_uiStateBits;     // +0x04, the bits of a widget's state this variable sets
};

// The variables are ordered by their state bits (TSortedArray<TGUIStateVarInfo>::FindSorted at 0x10021170)
struct TGUIStateVarInfo::Comparator
{
    static int Compare(const TGUIStateVarInfo& a, const TGUIStateVarInfo& b) { return a.m_uiStateBits - b.m_uiStateBits; }
};

} // namespace Toshi
#endif
