// Z:\Toshi\Source\TKernel\TKernelInterface.cpp - the construction: the file systems and the scheduler.
#define TOSHI_API __declspec(dllexport)
#include <direct.h>
#include "TNewDelete.h"
#include "TKernelSystem.h"
#include "TKernelFileManager.h"
#include "TKernelUsers.h"
#include "TCString.h"

namespace Toshi {

// The kernel as a user of the memory manager, and the one kernel there is.  name: guess
class TKernelUser
{
public:
    TKernelUser() : m_oUser("Toshi"), m_pKernel(0) { m_oUser.Register(); }
    ~TKernelUser() { m_oUser.Deregister(); }

    TUser m_oUser;
    TKernelInterface* m_pKernel;
};

TKernelInterface::TKernelInterface(int argc, char** const argv, bool dumpInfo)
    : m_fFPSTimer(0.0f), m_fAverageFPS(0.0f), m_bDumpInfo(dumpInfo), m_bPaused(false)
{
    static TKernelUser s_oUser;
    s_oUser.m_pKernel = this;

    {
        TCString workingDirectory;
        char buffer[260];
        char* directory = _getcwd(buffer, sizeof(buffer));
        if (directory != 0) {
            workingDirectory = directory;
        }

        TFileManager* fileManager = new TFileManager;
        TNativeFileSystem* localFiles = new TNativeFileSystem("local");
        localFiles->SetPrefix(workingDirectory);
        TNativeFileSystem* absoluteFiles = new TNativeFileSystem("abs");
        absoluteFiles->SetPrefix(TCString(""));
        new TNullFileSystem("null");
        fileManager->SetSystemPath(TCString("local"));
        new TMemFileSystem("mem");
    }

    if (dumpInfo) {
        DumpInfo();
    }
    m_pScheduler = new TScheduler(this);
}

} // namespace Toshi
