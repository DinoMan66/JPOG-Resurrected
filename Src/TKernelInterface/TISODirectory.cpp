// TISOFileSystem: the records of the path table and of the directories, and the search for a file.
#define TOSHI_API __declspec(dllexport)
#include <string.h>
#include "TNewDelete.h"
#include "TKernelSystem.h"
#include "TKernelFiles.h"

namespace Toshi {

// Exchanges two entries of a file list
void __stdcall TISOFileSystem::ISO9660File::Swap(ISO9660File& a, ISO9660File& b)
{
    ISO9660File temp = a;
    a = b;
    b = temp;
}

// Reads a path table record: name length, extended attribute length, first sector, parent directory, name.
// Returns the size of the record, which is always even
unsigned int TISOFileSystem::ISO9660Directory::ReadInFromPathTable(unsigned char* data, unsigned char& parent)
{
    int padding = 0;
    unsigned int nameLength = data[0];
    memcpy(&m_uLocation, data + 2, 4);
    unsigned short parentIndex;
    memcpy(&parentIndex, data + 6, 2);
    parent = (unsigned char)parentIndex;
    memcpy(m_acName, data + 8, nameLength);
    m_acName[nameLength] = 0;
    if (nameLength & 1) {
        padding = 1;
    }
    return nameLength + padding + 8;
}

// The file list is sorted by name (ReadFileList)
TISOFileSystem::ISO9660File* TISOFileSystem::ISO9660Directory::GetFile(const TCString& name)
{
    if (m_iFileCount < 0) {
        ReadFileList();
    }
    int low = 0;
    int high = m_iFileCount;
    int middle = high >> 1;
    while (low <= middle && middle < high) {
        int order = name.CompareNoCase(m_pFiles[middle].GetName(), -1);
        if (order == 0) {
            return &m_pFiles[middle];
        }
        if (order < 0) {
            high = middle;
        } else {
            low = middle + 1;
        }
        middle = ((high - low) >> 1) + low;
    }
    return 0;
}

// The printing itself is not in the game
void TISOFileSystem::ISO9660Directory::PrintDirs(bool recurse, bool readFiles, unsigned int indent)
{
    if (readFiles == true && m_iFileCount < 0) {
        ReadFileList();
    }
    if (m_ucSubDirCount == 0) {
        return;
    }
    if (recurse == true) {
        for (int i = 0; i < m_ucSubDirCount; i++) {
            m_pSubDirs[i].PrintDirs(true, readFiles, indent + 4);
        }
    }
}

// Takes the entry over from a directory record; the version number behind the ';' is cut off
void TISOFileSystem::ISO9660File::ReadFromBuffer(unsigned char* data, unsigned char length)
{
    unsigned char nameLength = data[0x20];
    memcpy(&m_uLocation, data + 2, 8);
    memcpy(&m_uLength, data + 10, 8);
    memcpy(m_acName, data + 0x21, nameLength);
    for (unsigned char i = 0; i < nameLength; i++) {
        if (m_acName[i] == ';') {
            m_acName[i] = 0;
            break;
        }
    }
}

} // namespace Toshi
