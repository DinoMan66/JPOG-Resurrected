// AOptions: loads the settings from their file.
#include "AOptions.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "TCString.h"
#include "TLString.h"
#include "TSystem.h"
#include "TNewDelete.h"

// After loading, the locale is the one that the options name; English when they name none or one that does not exist
AOptions::Result AOptions::LoadOptions()
{
    Result result = LoadOptions(-1, -1, Toshi::TCString(sm_szOptionsDir), Toshi::TCString(sm_szOptionsName));
    if (result == 0)
    {
        AOptionLoadEvent event;
        m_oOptionLoadEmitter.Throw(event);
    }
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (locale->GetCurrentLocaleInfo() != 0)
    {
        return result;
    }
    Toshi::TPCString name;
    Toshi::TLocaleInfo* info;
    if (GetOption("Locale", name))
    {
        info = locale->FindLocaleInfo(name);
    }
    else
    {
        info = locale->FindLocaleInfo("English");
    }
    if (info != 0)
    {
        locale->ChangeLocale(info);
    }
    else
    {
        locale->ChangeLocale("English");
    }
    return result;
}

// 0: loaded, 3: there is no such file, or it cannot be read
AOptions::Result AOptions::LoadOptions(int, int, const Toshi::TCString& directory, const Toshi::TCString& name)
{
    PPropertyReader reader;
    reader.SetAssertOnError(false);
    Toshi::TCString fileName;
    fileName.Format("%s\\%s.ini", directory.GetString(0), name.GetString(0));
    if (!reader.Open(fileName))
    {
        return static_cast<Result>(3);
    }
    PProperties* properties = new PProperties;
    if (reader.LoadPropertyBlock(*properties) == true)
    {
        delete m_pProperties;
        m_pProperties = properties;
        m_pCurrentProperties = properties;
        return static_cast<Result>(0);
    }
    return static_cast<Result>(3);
}
