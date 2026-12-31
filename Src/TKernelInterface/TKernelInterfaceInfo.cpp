// TKernelInterface: the report about the computer.
#define TOSHI_API __declspec(dllexport)
#include "TNewDelete.h"
#include "TKernelSystem.h"

namespace Toshi {

// Asks Windows for everything that such a report could want, and prints nothing in this build
void TKernelInterface::DumpInfo()
{
    OSVERSIONINFOEXA version;
    memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXA);
    if (!GetVersionExA((OSVERSIONINFOA*)&version)) {
        version.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
        GetVersionExA((OSVERSIONINFOA*)&version);
    }
    char windowsDirectory[MAX_PATH + 1];
    char systemDirectory[MAX_PATH + 1];
    GetWindowsDirectoryA(windowsDirectory, MAX_PATH);
    GetSystemDirectoryA(systemDirectory, MAX_PATH);
    DWORD computerNameSize = MAX_COMPUTERNAME_LENGTH + 1;
    char computerName[MAX_COMPUTERNAME_LENGTH + 2];
    GetComputerNameA(computerName, &computerNameSize);
    DWORD userNameSize = 256;
    char userName[257];
    GetUserNameA(userName, &userNameSize);
    SYSTEM_INFO systemInfo;
    GetSystemInfo(&systemInfo);
    MEMORYSTATUS memoryStatus;
    memoryStatus.dwLength = sizeof(memoryStatus);
    GlobalMemoryStatus(&memoryStatus);
}

} // namespace Toshi
