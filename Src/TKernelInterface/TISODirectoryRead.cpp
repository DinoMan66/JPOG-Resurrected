// TISOFileSystem: the volume descriptor, the file list of a directory and the way to a file by its path.
#define TOSHI_API __declspec(dllexport)
#include <string.h>
#include "TNewDelete.h"
#include "TKernelSystem.h"
#include "TKernelFiles.h"

namespace Toshi {

// The primary volume descriptor is sector 16 of the disc. Only the fields that are used are kept
void TISOFileSystem::ISO9660PVD::ReadInFromISO(TFile* file)
{
    char type = 0;
    char version = 0;
    unsigned int pathTablePosBE;
    unsigned int optionalPathTablePosBE;

    file->Seek(0x8000, TFile::TSEEK_SET);
    file->Read(&type, 1);
    file->Read(m_acStandardID, 5);
    m_acStandardID[5] = 0;
    file->Read(&version, 1);
    file->Seek(1, TFile::TSEEK_CUR);
    file->Read(m_acSystemID, 0x20);
    file->Read(m_acVolumeID, 0x20);
    file->Seek(8, TFile::TSEEK_CUR);
    file->Read(m_auVolumeSetSize, 8);       // the volume's size, which the next field replaces
    file->Seek(0x20, TFile::TSEEK_CUR);
    file->Read(m_auVolumeSetSize, 4);
    file->Read(m_auVolumeSequence, 4);
    file->Read(&m_uSectorSize, 4);
    file->Read(&m_uPathTableSize, 8);
    file->Read(&m_uPathTablePos, 4);
    file->Read(&pathTablePosBE, 4);
    file->Read(&m_uOptionalPathTablePos, 4);
    file->Read(&optionalPathTablePosBE, 4);
    file->Seek(0x22, TFile::TSEEK_CUR);     // the record of the root directory
    file->Read(m_acVolumeSetID, 0x80);
    file->Seek(0x80, TFile::TSEEK_CUR);     // publisher, data preparer and application
    file->Seek(0x80, TFile::TSEEK_CUR);
    file->Seek(0x80, TFile::TSEEK_CUR);
    file->Seek(0x25, TFile::TSEEK_CUR);     // copyright, abstract and bibliographic file
    file->Seek(0x25, TFile::TSEEK_CUR);
    file->Seek(0x25, TFile::TSEEK_CUR);
    file->Seek(0x11, TFile::TSEEK_CUR);     // four time stamps
    file->Seek(0x11, TFile::TSEEK_CUR);
    file->Seek(0x11, TFile::TSEEK_CUR);
    file->Seek(0x11, TFile::TSEEK_CUR);
    file->Seek(1, TFile::TSEEK_CUR);
    file->Seek(1, TFile::TSEEK_CUR);
    file->Seek(0x200, TFile::TSEEK_CUR);
    file->Seek(0x28C, TFile::TSEEK_CUR);
}

// Counts the files of the directory, reads their records and sorts them by name. The directory's own first record holds
// where it starts and how long it is
void TISOFileSystem::ISO9660Directory::ReadFileList()
{
    unsigned char record[0x20];
    unsigned int location;
    unsigned int length;

    m_iFileCount = 0;
    TFile* file = m_pFileSys->m_pISOFile;
    file->Seek(static_cast<unsigned short>(m_uLocation) * m_pFileSys->m_oPVD.m_uSectorSize, TFile::TSEEK_SET);
    file->Read(record, 0x20);
    memcpy(&location, record + 2, 8);
    memcpy(&length, record + 10, 8);
    unsigned char* buffer = static_cast<unsigned char*>(tmalloc(length, 0, -1));
    file->Seek(m_pFileSys->m_oPVD.m_uSectorSize * static_cast<unsigned short>(location), TFile::TSEEK_SET);
    file->Read(buffer, length);

    int fileCount = 0;
    unsigned char* data = buffer;
    unsigned int remaining = length;
    while (remaining > 0) {
        unsigned int recordLength = *data;
        if (recordLength == 0) {
            remaining--;
            data++;
        } else {
            unsigned char flags = data[0x19];
            remaining -= recordLength;
            data += recordLength;
            if ((flags & 2) == 0) {
                fileCount++;
            }
        }
    }
    m_iFileCount = fileCount;

    int index = 0;
    m_pFiles = static_cast<ISO9660File*>(tmalloc(fileCount * sizeof(ISO9660File), 0, -1));
    data = buffer;
    remaining = length;
    while (remaining > 0) {
        unsigned int recordLength = *data;
        if (recordLength == 0) {
            remaining--;
            data++;
        } else {
            unsigned char flags = data[0x19];
            remaining -= recordLength;
            if ((flags & 2) == 0) {
                m_pFiles[index++].ReadFromBuffer(data, recordLength);
            }
            data += recordLength;
        }
    }

    TCString name;
    for (int i = 0; i < index - 1; i++) {
        name = m_pFiles[i].GetName();
        for (int j = i + 1; j < index; j++) {
            if (name.CompareNoCase(m_pFiles[j].GetName(), -1) > 0) {
                ISO9660File::Swap(m_pFiles[i], m_pFiles[j]);
                name = m_pFiles[i].GetName();
            }
        }
    }
    tfree(buffer);
}

// Finds the file by its path and points the ISO file at it
bool TISOFileSystem::GetSubISOFile(TISOFile* file, const TCString& path)
{
    int separators[16];
    int separatorCount = 0;
    int i;
    for (i = 0; i < path.Length(); i++) {
        if (path[i] == '\\') {
            separators[separatorCount++] = i;
        }
    }

    int fileStart;
    int directoryStart = 0;
    int directoryLength = 0;
    if (separatorCount == 0 || separatorCount == 1) {
        fileStart = 1;
    } else {
        fileStart = separators[separatorCount - 1] + 1;
        directoryStart = separators[separatorCount - 2] + 1;
        directoryLength = fileStart - directoryStart - 1;
    }
    TCString fileName(path.GetString(fileStart));
    TCString directoryName;
    directoryName.Copy(path.GetString(directoryStart), directoryLength);

    int level = 0;
    ISO9660Directory* directory = m_pDirectories;
    TCString name;
    while (directory != 0) {
        if (level >= separatorCount - 1) {
            ISO9660File* entry = directory->GetFile(fileName);
            if (entry != 0) {
                file->m_uStart = m_oPVD.m_uSectorSize * entry->m_uLocation;
                file->m_iSize = entry->m_uLength;
                return true;
            }
            return false;
        }
        name.Copy(TCString(path.GetString(separators[level] + 1)), separators[level + 1] - separators[level] - 1);
        directory = directory->GetSubDir(name);
        level++;
    }
    return false;
}

} // namespace Toshi
