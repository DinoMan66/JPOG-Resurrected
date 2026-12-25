// AGUICommands: finding a command by its name.
#include "AGUICommands.h"
#include "TNewDelete.h"

AGUICommands* AGUICommands::ms_pSingleton;

Toshi::TLString __stdcall AGUICommands::GetCommandString(eSimJPCommandEnum command)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (command == 0 || command == 0xA6)
    {
        return Toshi::TLString();
    }
    return locale->Get(ms_pSingleton->m_piTextIDs[command]);
}

AGUICommands::eSimJPCommandEnum __stdcall AGUICommands::FindCommand(const Toshi::TPCString& name)
{
    eSimJPCommandEnum command;
    if (!ms_pSingleton->m_oCommands.Get(name, command))
    {
        return static_cast<eSimJPCommandEnum>(-1);
    }
    return command;
}

Toshi::TPCString __stdcall AGUICommands::GetCommandName(eSimJPCommandEnum command)
{
    if (command == -1)
    {
        return Toshi::TPCString();
    }
    return ms_pSingleton->m_aoNames[command];
}
