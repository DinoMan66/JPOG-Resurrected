// ASoundManager: loads and frees the samples in one folder of Data\Sound. The file names, without their extension, are the
// names that the table of the samples knows. Apart from the map's functions, which these call out of line (TU-split rule).
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASoundManager.h"
#include "TCString.h"
#include "TFile.h"
#include "TMap.h"
#include "TNewDelete.h"
#include "TNullFile.h"
#include "TSystem.h"

// One entry for each ASample::SAMPLECLASS
struct ASoundClassInfo                                      // name: guess (0x8422e0)
{
    /* 0x00 */ const char* m_szFolder;
    /* 0x04 */ float m_fVolume;
    /* 0x08 */ float m_unk08;
};

extern ASoundClassInfo g_8422e0[];

// Any file of the folder counts
bool ASoundManager::LoadSection(ASample::SAMPLECLASS sampleClass, const char* name)
{
    Toshi::TCString path("Data\\Sound\\");
    path.Concat(g_8422e0[sampleClass].m_szFolder, -1);
    path.Concat("\\", -1);
    path.Concat(name, -1);
    path = s_pFileSystem->MakeInternalPath(path);
    Toshi::TCString fileName;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (bool found = s_pFileSystem->GetFirstFile(path, fileName, 0xFFFFFFF); found == true;
         found = s_pFileSystem->GetNextFile(fileName, 0xFFFFFFF))
    {
        Toshi::TCString sampleName(fileName.Mid(0, fileName.Length() - 4).MakeUpper());
        Toshi::TPCString pooledName;
        if (sampleName.Compare("VSSVER", -1) == 0)
        {
            continue;
        }
        pooledName = pool->GetOptional(sampleName);
        if (pooledName.IsEmpty())
        {
            continue;
        }
        SampleMap::Iterator it = s_oFileToEnum.FindKey(pooledName);
        if (it.IsValid())
        {
            s_aSamples[it->m_oValue]->vf1(name);
        }
    }
    return true;
}

// Only marks the samples and frees their data
bool ASoundManager::UnLoadSection(ASample::SAMPLECLASS sampleClass, const char* name)
{
    Toshi::TCString path("Data\\Sound\\");
    path.Concat(g_8422e0[sampleClass].m_szFolder, -1);
    path.Concat("\\", -1);
    path.Concat(name, -1);
    path = s_pFileSystem->MakeInternalPath(path);
    Toshi::TCString fileName;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (bool found = s_pFileSystem->GetFirstFile(path, fileName, 1); found == true;
         found = s_pFileSystem->GetNextFile(fileName, 1))
    {
        Toshi::TCString sampleName(fileName.Mid(0, fileName.Length() - 4).MakeUpper());
        Toshi::TPCString pooledName;
        if (sampleName.Compare("VSSVER", -1) == 0)
        {
            continue;
        }
        pooledName = pool->GetOptional(sampleName);
        if (pooledName.IsEmpty())
        {
            continue;
        }
        SampleMap::Iterator it = s_oFileToEnum.FindKey(pooledName);
        if (it.IsValid())
        {
            ASample* sample = s_aSamples[it->m_oValue];
            sample->m_uiFlags |= 4;
            sample->vf2();
        }
    }
    return true;
}
