// TFileManager: the search in one of its two lists (the public FindFileSystem calls it out of line, TU-split rule).
#define TOSHI_API __declspec(dllexport)
#include "TKernelFiles.h"
#include "TKernelFileManager.h"

namespace Toshi {

TFileSystem* __stdcall TFileManager::FindFileSystem(TDList<TFileSystem, 0>& fileSystems, const TCString& name)
{
    TFileSystem* fileSystem = static_cast<TFileSystem*>(fileSystems.m_oRoot.m_pNext);
    while (fileSystem != &fileSystems.m_oRoot) {
        if (name == fileSystem->GetName()) {
            return fileSystem;
        }
        fileSystem = static_cast<TFileSystem*>(fileSystem->m_pNext);
    }
    return 0;
}

// "name:path" asks the file system of that name; without one, or when it does not have the file, the file systems on
// the system path are tried in order
TFile* TFileManager::CreateFile(const TCString& path, unsigned int flags)
{
    ValidateSystemPath();
    int colon = path.Find(':', 0);
    if (colon >= 0) {
        TCString fileSystemName;
        TCString fileName;
        fileSystemName.Copy(path, colon);
        fileName.Copy(path.GetString(colon + 1), -1);
        TFileSystem* fileSystem = FindFileSystem(fileSystemName);
        if (fileSystem != 0) {
            return fileSystem->CreateFile(fileName, flags);
        }
    }
    for (TFileSystem* fileSystem = static_cast<TFileSystem*>(m_oPrefixedSystems.m_oRoot.m_pNext); fileSystem != &m_oPrefixedSystems.m_oRoot;
         fileSystem = static_cast<TFileSystem*>(fileSystem->m_pNext)) {
        TFile* file = fileSystem->CreateFile(path, flags);
        if (file != 0) {
            return file;
        }
    }
    return 0;
}

// Rebuilds the list of the file systems on the system path, in the order of the path
void TFileManager::ValidateSystemPath()
{
    if (m_bSystemPathValid) {
        return;
    }
    TFileSystem* fileSystem = static_cast<TFileSystem*>(m_oPrefixedSystems.m_oRoot.m_pPrev);
    while (fileSystem != &m_oPrefixedSystems.m_oRoot) {
        fileSystem->m_pPrev->m_pNext = fileSystem->m_pNext;
        fileSystem->m_pNext->m_pPrev = fileSystem->m_pPrev;
        fileSystem->m_pNext = fileSystem;
        fileSystem->m_pPrev = fileSystem;
        TGenericDList::TNode* node = fileSystem;
        node->m_pPrev = &m_oMountedSystems.m_oRoot;
        node->m_pNext = m_oMountedSystems.m_oRoot.m_pNext;
        m_oMountedSystems.m_oRoot.m_pNext = node;
        node->m_pNext->m_pPrev = node;
        fileSystem = static_cast<TFileSystem*>(m_oPrefixedSystems.m_oRoot.m_pPrev);
    }
    TSysPathIter iter(m_oSystemPath);
    TCString name;
    if (iter.First(name)) {
        do {
            fileSystem = FindFileSystem(m_oMountedSystems, name);
            if (fileSystem != 0) {
                fileSystem->m_pPrev->m_pNext = fileSystem->m_pNext;
                fileSystem->m_pNext->m_pPrev = fileSystem->m_pPrev;
                fileSystem->m_pNext = fileSystem;
                fileSystem->m_pPrev = fileSystem;
                TGenericDList::TNode* node = fileSystem;
                node->m_pNext = &m_oPrefixedSystems.m_oRoot;
                node->m_pPrev = m_oPrefixedSystems.m_oRoot.m_pPrev;
                m_oPrefixedSystems.m_oRoot.m_pPrev = node;
                node->m_pPrev->m_pNext = node;
            }
        } while (iter.Next(name));
    }
    m_bSystemPathValid = true;
}

} // namespace Toshi
