// TISOFileSystem: the path of a file inside the image.
#define TOSHI_API __declspec(dllexport)
#include "TNewDelete.h"
#include "TKernelSystem.h"
#include "TKernelFiles.h"
#include "TKernelFileManager.h"

namespace Toshi {

// The prefix of the file system and the path from its root, with backslashes
TCString TISOFileSystem::MakeInternalPath(const TCString& path) const
{
    TCString result(m_oPrefix);
    int length = result.Length();
    if (length > 0)
    {
        const char* last = &result[length - 1];
        if (*last == '/' || *last == '\\')
        {
            result.Truncate(length - 1);
        }
    }
    TCString internalPath(TFileManager::s_pFileManager->MakeAbsolutePath(path));
    length = internalPath.Length();
    for (int i = 0; i < length; i++)
    {
        if (internalPath[i] == '/')
        {
            internalPath[i] = '\\';
        }
    }
    result += internalPath;
    return result;
}

} // namespace Toshi
