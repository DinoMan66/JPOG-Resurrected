// TClass::DumpObjectClassTree. It calls FindRecurse and RecurseTree out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelClass.h"
#include "TKernelObject.h"
#include "TCString.h"

namespace Toshi {

static int s_iDumpDepth;    // name: guess - how deep in the tree the class being printed is

// name: guess
static bool __stdcall EnterClass(TClass* cls, void* data)
{
    s_iDumpDepth++;
    return true;
}

// name: guess
static bool __stdcall LeaveClass(TClass* cls, void* data)
{
    s_iDumpDepth--;
    return true;
}

// Prints the class, indented by its depth in the tree.   name: guess
static bool __stdcall PrintClass(TClass* cls, void* data)
{
    for (int i = 0; i < s_iDumpDepth; i++) {
        TCString().Format("    ").Print();
    }
    TCString().Format("%s %u.%u\n", cls->GetName(), cls->GetVersionMajor(), cls->GetVersionMinor()).Print();
    return true;
}

void TClass::DumpObjectClassTree()
{
    s_iDumpDepth = 0;
    ((TClass*)FindRecurse("TObject", &TObject::m_sClass, false))->RecurseTree(EnterClass, LeaveClass, PrintClass, 0);
}

} // namespace Toshi
