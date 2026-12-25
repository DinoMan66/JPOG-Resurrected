// TDLL - kernel-internal declaration: a dynamically loaded library (filename + module handle).
#ifndef TKERNELDLL_H
#define TKERNELDLL_H
#include <windows.h>
// windows.h renames CreateFile to CreateFileA; the Toshi file system methods are recorded (exported) as CreateFile.
#undef CreateFile
#include "TCString.h"

namespace Toshi {

// The copy constructor and the assignment are the implicit ones: the ones of TKernelInterfaceDLL have them inlined.
class __declspec(dllexport) TDLL
{
public:
    TDLL();
    virtual ~TDLL();

    bool Load(const TCString& filename);
    void Unload();
    const void* GetDLL();
    const TCString& GetFilename();
    void* GetAddress(const TCString& name);

private:
    TCString m_oFilename;               // +0x04
    HMODULE m_hModule;                  // +0x0C
};

} // namespace Toshi
#endif
