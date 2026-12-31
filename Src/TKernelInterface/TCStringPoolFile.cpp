// TCStringPool: the table of strings as a file: the number of strings, the size of the text and the strings one after another.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TKernelFileManager.h"
#include "TKernelFiles.h"
#include "TPString.h"

namespace Toshi {

bool TCStringPool::ReadFile(const char* name)
{
    TFileManager* manager = TFileManager::s_pFileManager;
    TFile* file = manager->CreateFile(TCString(name), 1);
    if (file == 0) {
        return false;
    }
    unsigned int count = 0;
    int size = 0;
    file->Read(&count, 4);
    file->Read(&size, 4);
    if (count == 0 || size == 0) {
        return false;
    }
    char* buffer = static_cast<char*>(tmalloc(size, 0, -1));
    int read = file->Read(buffer, size);
    TFileManager::s_pFileManager->DestroyFile(file);
    if (read != size) {
        tfree(buffer);
        return false;
    }

    // the strings stay in the buffer
    m_oEntries.SetCount(count);
    TPooledCString* strings = new TPooledCString[count];
    int start = 0;
    for (unsigned int i = 0; i < count; i++) {
        int end = start;
        char* text = buffer + start;
        while (buffer[end] != 0) {
            end++;
        }
        m_oEntries[i].m_oKey = text;
        m_oEntries[i].m_oValue = &strings[i];
        strings[i].m_oString.ForceSetData(text, end - start);
        m_oEntries[i].m_oValue->m_pStringPool = this;
        m_oEntries[i].m_oValue->m_iRefCount++;
        start = end + 1;
    }
    return true;
}

bool TCStringPool::WriteFile(const char* name)
{
    TFileManager* manager = TFileManager::s_pFileManager;
    TFile* file = manager->CreateFile(TCString(name), 10);
    if (file == 0) {
        return false;
    }
    StringMap::Iterator begin = m_oEntries.Begin();
    int count = m_oEntries.Count();
    file->Write(&count, 4);
    int size = 0;
    StringMap::Iterator it;
    for (it = begin; it.IsValid(); ++it) {
        size += it->m_oValue->m_oString.Length() + 1;
    }
    file->Write(&size, 4);
    for (it = begin; it.IsValid(); ++it) {
        const TCString& string = it->m_oValue->m_oString;
        const char* text = string.GetString(0);
        file->Write(text, string.Length() + 1);
    }
    TFileManager::s_pFileManager->DestroyFile(file);
    return true;
}

} // namespace Toshi
