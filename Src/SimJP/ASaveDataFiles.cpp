// ASaveData: the files of a save game.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyWriter.h"
#include "TNewDelete.h"
#include "TNullFile.h"
#include "TSystem.h"

bool ASaveData::CreateNull(int unk1, int unk2, const Toshi::TCString& name)
{
    m_oDirectory = "";
    m_oFileName = name;
    m_unk28 = unk1;
    m_unk2C = unk2;
    m_iMode = 0;
    m_iNumBinarySubFiles = 0;
    Toshi::TCString fileName = CreateFullFileName(m_oDirectory, m_oFileName, -1);
    m_eFileType = static_cast<SAVEFILE_TYPE>(1);
    m_bClassVersionsAvailable = true;
    m_pNullFile = Toshi::TNullFileSystem::GetNullFileSystem()->CreateFile(fileName, 0xC);
    if (m_pNullFile)
    {
        m_pFile = m_pNullFile;
        WriteHeaderBlock();
        if (m_bClassVersionsAvailable)
        {
            WriteClassBlock();
        }
        return true;
    }
    return false;
}

Toshi::TFile* ASaveData::CreateBinarySubFile(Toshi::TCString& name)
{
    m_eLastError = static_cast<SAVEDATA_ERROR>(0);
    PutValue("SaveDataBinary", Toshi::TSystem::GetCStringPool()->Get(name));
    Toshi::TCString fileName = CreateFullFileName(m_oDirectory, m_oFileName, m_iNumBinarySubFiles);
    Toshi::TFile* file;
    if (m_pNullFile)
    {
        file = Toshi::TNullFileSystem::GetNullFileSystem()->CreateFile(name, 0xC);
    }
    else
    {
        file = Toshi::TFile::Create(fileName, 0xC);
        if (!file)
        {
            file = Toshi::TNullFileSystem::GetNullFileSystem()->CreateFile(name, 0xC);
        }
    }
    m_iNumBinarySubFiles++;
    return file;
}

Toshi::TFile* ASaveData::OpenBinarySubFile(Toshi::TCString& name)
{
    m_eLastError = static_cast<SAVEDATA_ERROR>(0);
    Toshi::TPCString value;
    GetValue("SaveDataBinary", value);
    Toshi::TCString fileName = CreateFullFileName(m_oDirectory, m_oFileName, m_iNumBinarySubFiles);
    m_iNumBinarySubFiles++;
    return Toshi::TFile::Create(fileName, 1);
}

void ASaveData::PostFixFileName(Toshi::TCString& name, int index)
{
    if (index >= 0)
    {
        Toshi::TCString original(name);
        name.Format("%s%i", original.GetString(0), index);
    }
}

Toshi::TCString ASaveData::CreateFullFileName(const Toshi::TCString& directory, const Toshi::TCString& fileName, int index)
{
    Toshi::TCString fullName;
    Toshi::TCString name(m_oName);
    if (index != -1)
    {
        if (name.IsEmpty())
        {
            if (index < 10)
            {
                fullName.Format("%s/%s.s0%i", directory.GetString(0), fileName.GetString(0), index);
            }
            else
            {
                fullName.Format("%s/%s.s%i", directory.GetString(0), fileName.GetString(0), index);
            }
        }
        else
        {
            if (index < 10)
            {
                fullName.Format("%s/%s/%s.s0%i", directory.GetString(0), name.GetString(0), fileName.GetString(0), index);
            }
            else
            {
                fullName.Format("%s/%s/%s.s%i", directory.GetString(0), name.GetString(0), fileName.GetString(0), index);
            }
        }
    }
    else
    {
        if (name.IsEmpty())
        {
            fullName.Format("%s/%s.sav", directory.GetString(0), fileName.GetString(0));
        }
        else
        {
            fullName.Format("%s/%s/%s.sav", directory.GetString(0), name.GetString(0), fileName.GetString(0));
        }
    }
    return fullName;
}

void ASaveData::AddSaveSize(Toshi::TFile* file)
{
    if (m_pNullFile)
    {
        m_iSaveSize += static_cast<Toshi::TNullFile*>(file)->GetBytesWritten();
    }
}

// Writes what is left of the save to its file, or frees the file that was read
void ASaveData::Destroy()
{
    if (m_eFileType == 0)
    {
        m_iMode = -1;
        if (m_pWriter && m_pWriter->IsFileValid() == true)
        {
            Toshi::TSystem::GetCStringPool();
            m_pWriter->PutBlockHeader(sm_psHeaderBlockName);
            if (m_pHeaderBlock)
            {
                PPropertyValue numBinarySubFiles(m_iNumBinarySubFiles);
                m_pHeaderBlock->PutProperty(sm_psNumBinarySubFiles, numBinarySubFiles);
                m_pWriter->PutPropertyBlock(m_pHeaderBlock);
            }
            if (m_pClassBlock)
            {
                m_pWriter->PutBlockHeader(sm_psClassBlockName);
                m_pWriter->PutPropertyBlock(m_pClassBlock);
            }
            m_pWriter->PutBlockHeader(sm_psDataBlockName);
            m_pWriter->PutPropertyBlock(m_pDataBlock);
            m_pWriter->Close();
            delete m_pHeaderBlock;
            delete m_pClassBlock;
            delete m_pDataBlock;
            delete m_pWriter;
            m_pHeaderBlock = 0;
            m_pClassBlock = 0;
            m_pDataBlock = 0;
            m_pWriter = 0;
            if (m_pNullFile)
            {
                m_iNumBinarySubFiles = 0;
                m_iSaveSize += static_cast<Toshi::TNullFile*>(m_pNullFile)->GetBytesWritten();
            }
            return;
        }
        if (m_pReader)
        {
            if (m_pHeaderBlock)
            {
                delete m_pHeaderBlock;
                m_pHeaderBlock = 0;
            }
            if (m_pClassBlock)
            {
                delete m_pClassBlock;
                m_pClassBlock = 0;
            }
            if (m_pDataBlock)
            {
                delete m_pDataBlock;
                m_pDataBlock = 0;
            }
            delete m_pReader;
            m_pReader = 0;
        }
        if (m_pDataBlock)
        {
            delete m_pDataBlock;
            m_pDataBlock = 0;
            return;
        }
    }
    else
    {
        if (m_pFile)
        {
            Toshi::TFile::Destroy(m_pFile);
            m_pFile = 0;
        }
        if (m_pNullFile)
        {
            m_iNumBinarySubFiles = 0;
            m_iSaveSize += static_cast<Toshi::TNullFile*>(m_pNullFile)->GetBytesWritten();
        }
    }
    m_oName = "";
    m_oFileName = "";
    m_oDirectory = "";
    m_oDisplayName = "";
    m_oClassVersions.Clear();
    m_eLastError = static_cast<SAVEDATA_ERROR>(0);
}
