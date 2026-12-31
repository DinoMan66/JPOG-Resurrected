// TClass::RecurseTree: DumpObjectClassTree calls it out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelClass.h"
#include "TKernelObject.h"

namespace Toshi {

// Visits this class and everything below it. The classes below are only visited when onVisit returns true.
void TClass::RecurseTree(TreeFn onEnter, TreeFn onLeave, TreeFn onVisit, void* data)
{
    bool visitChildren = onVisit ? onVisit(this, data) : false;
    if (visitChildren == true) {
        if (onEnter) {
            onEnter(this, data);
        }
        RecurseTree2(onEnter, onLeave, onVisit, data);
        if (onLeave) {
            onLeave(this, data);
        }
    }
}

} // namespace Toshi
