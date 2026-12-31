// Z:\Toshi\Source\TKernel\TClass.cpp - TClass::IsA, kept in a file of its own: the original calls IsExactly
// out of line here, and our compiler build would inline it from the same file (MATCHING_NOTES #23).
#define TOSHI_API __declspec(dllexport)
#include "TKernelClass.h"
#include "TStack.h"
#include "TKernelObject.h"
#include "TKernelMisc.h"

namespace Toshi {

bool TClass::IsA(const TClass& other) const
{
    for (const TClass* cls = this; cls != 0; cls = cls->m_pParent)
    {
        if (cls->IsExactly(other) == true)
        {
            return true;
        }
    }
    return false;
}

// Compares the two chains of base classes from the top: the last class that they share is the answer
const TClass* __stdcall TClass::FindCommonBaseClass(const TClass& a, const TClass& b)
{
    TCountedStack<const TClass*, 16> chainB;
    TCountedStack<const TClass*, 16> chainA;
    if (&a == &b) {
        return &a;
    }
    for (const TClass* classA = &a; classA != 0; classA = classA->m_pParent) {
        chainA.Push(classA);
    }
    for (const TClass* classB = &b; classB != 0; classB = classB->m_pParent) {
        chainB.Push(classB);
    }
    const TClass* common = 0;
    while (!chainA.IsEmpty() && !chainB.IsEmpty()) {
        const TClass* top = chainA.Top();
        if (top != chainB.Top()) {
            break;
        }
        common = top;
        chainA.Pop();
        chainB.Pop();
    }
    return common;
}

} // namespace Toshi
