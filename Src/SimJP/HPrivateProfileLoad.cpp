#include <string.h>
#include "HPrivateProfile.h"
#include "TCString.h"
#include "TFile.h"
#include "TMemory.h"

// Loads fileName into g_84b380, unless it is the file already loaded.
bool __stdcall f483ea0(const char* fileName)
{
    if (_stricmp(fileName, g_84b300) == 0)
    {
        return true;
    }
    HUnloadFile();
    strncpy(g_84b300, fileName, 0x7f);
    Toshi::TFile* file = Toshi::TFile::Create(Toshi::TCString(Toshi::TWString(fileName)), 1);
    if (file)
    {
        int size = file->GetSize();
        g_84b380 = static_cast<char*>(tmalloc(size + 1, 0, -1));
        file->Read(g_84b380, size);
        Toshi::TFile::Destroy(file);
        g_84b380[size] = 0;
        return true;
    }
    HUnloadFile();
    return false;
}
