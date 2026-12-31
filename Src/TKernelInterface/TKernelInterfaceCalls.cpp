// TKernelInterface: a function that calls other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TNewDelete.h"
#include "TKernelSystem.h"

namespace Toshi {

void TKernelInterface::UnloadInterface(const TCString& name)
{
    TKernelInterfaceDLL* dll = FindInterface(name);
    if (dll != 0) {
        UnloadInterface(*dll);
    }
}

// The DLL that is already loaded, or 0 when it cannot be loaded
TKernelInterfaceDLL* TKernelInterface::LoadInterface(const TCString& name)
{
    TKernelInterfaceDLL* dll = FindInterface(name);
    if (dll != 0) {
        return dll;
    }
    dll = new TKernelInterfaceDLL;
    if (!dll->Load(name)) {
        delete dll;
        return 0;
    }
    m_oInterfaces.InsertHead(dll);
    return dll;
}

TKernelInterface::~TKernelInterface()
{
    m_pScheduler->DestroyAllTasks();
    m_pScheduler = 0;
}

} // namespace Toshi
