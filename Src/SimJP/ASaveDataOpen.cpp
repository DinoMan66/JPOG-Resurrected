// ASaveData::Open: opens a save for reading, as text (the header block is read at once) or as a binary file.
// The original has local out-of-line copies of the string assignment and destructors in this file
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASaveData.h"
#include "PPropertyReader.h"
#include "PPropertyWriter.h"
#include "TFile.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The names of the blocks and header values; Open and CreateNew both start with this.
inline void ASaveData::InitialiseStatics()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    sm_psHeaderBlockName = pool->Get("Header");
    sm_psClassBlockName = pool->Get("Class");
    sm_psDataBlockName = pool->Get("Data");
    sm_psOurHeader = pool->Get("SIMJPsave");
    sm_psOurVersion = pool->Get("00.10.00C");
    sm_psName = pool->Get("Name");
    sm_psVersion = pool->Get("Version");
    sm_psPlayerMoney = pool->Get("PlayerMoney");
    sm_psGameYear = pool->Get("GameYear");
    sm_psGameMonth = pool->Get("GameMonth");
    sm_psParkRating = pool->Get("ParkRating");
    sm_psSaveName = pool->Get("SaveName");
    sm_psLocalTime1 = pool->Get("LocalTime1");
    sm_psLocalTime2 = pool->Get("LocalTime2");
    sm_psFreePlay = pool->Get("Free Play");
    sm_psNumBinarySubFiles = pool->Get("NumBinarySubFiles");
    sm_bInitialisedStatics = true;
}

bool ASaveData::Open(const Toshi::TCString& directory, const Toshi::TCString& fileName, const Toshi::TWString& name)
{
    if (!sm_bInitialisedStatics)
    {
        InitialiseStatics();
    }
    m_eLastError = static_cast<SAVEDATA_ERROR>(0);
    m_eFileType = m_unk60 == false ? static_cast<SAVEFILE_TYPE>(1) : static_cast<SAVEFILE_TYPE>(0);
    m_bClassVersionsAvailable = true;
    m_oDirectory = directory;
    m_oFileName = fileName;
    m_oName = name;
    m_iNumBinarySubFiles = 0;
    m_iMode = 1;
    Toshi::TCString fullName = CreateFullFileName(m_oDirectory, m_oFileName, -1);
    if (m_eFileType == 0)
    {
        Toshi::TPCString blockName;
        m_pReader = new PPropertyReader;
        m_pReader->SetAssertOnError(false);
        if (!m_pReader->Open(fullName))
        {
            return false;
        }
        if (!m_pReader->LoadBlockHeader(blockName) || blockName != sm_psHeaderBlockName)
        {
            delete m_pReader;
            m_pReader = 0;
            return false;
        }
        m_pHeaderBlock = m_pReader->LoadPropertyBlock();
    }
    else
    {
        m_pFile = Toshi::TFile::Create(fullName, 1);
        if (!m_pFile)
        {
            return false;
        }
    }
    ReadHeaderBlock();
    return true;
}

bool ASaveData::CreateNew(const Toshi::TCString& directory, const Toshi::TCString& name, const Toshi::TWString& displayName, SAVEFILE_TYPE type)
{
    if (!sm_bInitialisedStatics)
    {
        InitialiseStatics();
    }
    m_eLastError = static_cast<SAVEDATA_ERROR>(0);
    m_eFileType = type;
    // The original tests the type here and stores true either way.
    m_bClassVersionsAvailable = true;
    m_oDirectory = directory;
    m_oFileName = name;
    m_oName = displayName;
    m_iMode = 0;
    m_iNumBinarySubFiles = 0;
    Toshi::TCString fullName = CreateFullFileName(m_oDirectory, m_oFileName, -1);
    if (m_eFileType == 0)
    {
        m_pWriter = new PPropertyWriter;
        m_pHeaderBlock = new PProperties;
        m_pClassBlock = new PProperties;
        m_pDataBlock = new PProperties;
        m_pWriter->PrintUnsignedAsHex(false);
        WriteHeaderBlock();
        WriteClassBlock();
        m_pProperties = m_pDataBlock;
        m_itCurValue = m_pProperties->Begin();
        OuterSection* section = new OuterSection;
        section->m_itCurValue = m_itCurValue;
        m_oOuterSections.InsertHead(section);
        if (m_pWriter->Open(Toshi::TWString(fullName)) != true)
        {
            delete m_pHeaderBlock;
            delete m_pClassBlock;
            delete m_pDataBlock;
            delete m_pWriter;
            m_pHeaderBlock = 0;
            m_pClassBlock = 0;
            m_pDataBlock = 0;
            m_pWriter = 0;
            return false;
        }
        return true;
    }
    m_pFile = Toshi::TFile::Create(fullName, 10);
    if (!m_pFile)
    {
        return false;
    }
    WriteHeaderBlock();
    if (m_bClassVersionsAvailable)
    {
        WriteClassBlock();
    }
    return true;
}
