// TKernelInterface: a function that calls other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelSystem.h"

namespace Toshi {

void TKernelInterface::UnloadInterface(const TCString& name)
{
    TKernelInterfaceDLL* dll = FindInterface(name);
    if (dll != 0) {
        UnloadInterface(*dll);
    }
}

} // namespace Toshi
