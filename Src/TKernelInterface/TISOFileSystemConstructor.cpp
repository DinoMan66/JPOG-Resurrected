// TISOFileSystem: the constructor. It reads the volume descriptor and the path table of the disc image.
#define TOSHI_API __declspec(dllexport)
#include "TNewDelete.h"
#include "TKernelSystem.h"
#include "TKernelFileManager.h"
#include "TKernelFiles.h"

namespace Toshi {

TISOFileSystem* TISOFileSystem::ISO9660PVD::m_pFileSys;
TISOFileSystem* TISOFileSystem::ISO9660Directory::m_pFileSys;

// inline: the TISOFileSystem constructor builds the directories in place; still exported
inline TISOFileSystem::ISO9660Directory::ISO9660Directory()
{
    m_pSubDirs = 0;
    m_pFiles = 0;
    m_iFileCount = -1;
}

TISOFileSystem::TISOFileSystem(const char* name, const TCString& path) : TFileSystem(name), m_pISOFile(0), m_pDirectories(0)
{
    ISO9660Directory::m_pFileSys = this;
    ISO9660PVD::m_pFileSys = this;
    TFileManager::s_pFileManager->MountFileSystem(this);
    m_pISOFile = TFile::Create(path, 0x11);
    if (m_pISOFile == 0) {
        return;
    }
    m_oPVD.ReadInFromISO(m_pISOFile);

    unsigned char* table = static_cast<unsigned char*>(tmalloc(m_oPVD.m_uPathTableSize, 0, -1));
    m_pISOFile->Seek(m_oPVD.GetPathTableBytePos(), TFile::TSEEK_SET);
    m_pISOFile->Read(table, m_oPVD.m_uPathTableSize);

    // a record is its name and 8 bytes, filled up to an even size
    unsigned int remaining = m_oPVD.m_uPathTableSize;
    unsigned char* data = table;
    m_iDirectoryCount = 0;
    while (remaining > 0) {
        unsigned int nameLength = *data;
        unsigned int recordLength = nameLength + 8;
        if (nameLength & 1) {
            recordLength++;
        }
        remaining -= recordLength;
        data += recordLength;
        m_iDirectoryCount++;
    }

    m_pDirectories = new ISO9660Directory[m_iDirectoryCount];
    unsigned char* parents = static_cast<unsigned char*>(tmalloc(m_iDirectoryCount, 0, -1));
    data = table;
    int i;
    for (i = 0; i < m_iDirectoryCount; i++) {
        data += m_pDirectories[i].ReadInFromPathTable(data, parents[i]);
    }

    // the subdirectories of a directory follow one another; the parents count from 1, and the root is its own parent
    for (i = 0; i < m_iDirectoryCount; i++) {
        int subDirCount = 0;
        ISO9660Directory* subDirs = 0;
        for (int j = 0; j < m_iDirectoryCount; j++) {
            if (parents[j] - 1 == i && j != i) {
                subDirCount++;
                if (subDirs == 0) {
                    subDirs = &m_pDirectories[j];
                }
            }
        }
        m_pDirectories[i].SetSubDirs(subDirs, subDirCount);
    }
    tfree(table);
    tfree(parents);
}

unsigned int TISOFileSystem::GetBytePos(unsigned int sector) const
{
    return m_oPVD.GetBytePos(sector);
}

} // namespace Toshi
