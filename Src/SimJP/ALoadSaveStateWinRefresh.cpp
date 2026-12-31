// ALoadSaveStateWin::RefreshGameList: looks for the save games on the disk.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "AStateClasses.h"
#include "ALoadSaveState.h"
#include "TCString.h"
#include "TFile.h"
#include "TNewDelete.h"
#include "TNullFile.h"
#include "TSystem.h"

// Returns the number of save games. The name of one is the name of its .sav file without the extension.
int ALoadSaveStateWin::RefreshGameList()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCString path = m_pFileSystem->MakeInternalPath(Toshi::TCString("Data\\SaveGame"));
    Toshi::TCString file;
    Toshi::TWString gameName;
    for (Toshi::TArray<ASaveHeader*>::Iterator it = s_oSaveHeaders.Begin(); it != s_oSaveHeaders.End(); ++it)
    {
        delete *it;
    }
    s_oSaveHeaders.Clear();

    int numGames = 0;
    bool found = m_pFileSystem->GetFirstFile(path, file, 3);
    while (found == true)
    {
        if (file.Mid(file.Length() - 4, 4).CompareNoCase(".sav", -1) == 0)
        {
            gameName = file.Mid(0, file.Length() - 4);
            Toshi::TLString name = locale->GetTemporary(gameName);
            ASaveHeader* header = new ASaveHeader();
            header->m_oName = name;
            header->m_unk10 = 0;
            Toshi::TCString fileName("Data\\SaveGame\\");
            fileName.Concat(file, -1);
            Toshi::TFile* saveFile = m_pFileSystem->CreateFile(fileName, 1);
            if (saveFile)
            {
                header->m_uiDate = saveFile->GetDate();
                Toshi::TFile::Destroy(saveFile);
            }
            UpdateHeaderInfo(name, *header);
            s_oSaveHeaders.Add(header);
            numGames++;
        }
        found = m_pFileSystem->GetNextFile(file, 3);
    }
    return numGames;
}
