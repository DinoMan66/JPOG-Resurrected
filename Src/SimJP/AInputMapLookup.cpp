// AInputMap: which button does what.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AInputMap.h"
#include "TNewDelete.h"

AInputMap::~AInputMap()
{
    ms_pSingleton = 0;
}

void AInputMap::AddInputMapping(AGUICommands::eSimJPCommandEnum command, int doodad, Toshi::TInputInterface::EventType type)
{
    if (!IsInput(doodad, command))
    {
        m_oCommands.Insert(doodad, command);
        m_oDoodads.Insert(command, doodad);
    }
}

bool AInputMap::IsInput(int doodad, AGUICommands::eSimJPCommandEnum command)
{
    DoodadCommandMap::Iterator it;
    for (it = m_oCommands.FindKey(doodad); it.IsValid() && doodad == it->m_oKey; ++it)
    {
        if (command == it->m_oValue)
        {
            return true;
        }
    }
    return false;
}

AGUICommands::eSimJPCommandEnum AInputMap::GetNextInputMapping(int doodad, DoodadCommandMap::Iterator& it)
{
    if (!it.IsValid() || doodad != it->m_oKey)
    {
        return static_cast<AGUICommands::eSimJPCommandEnum>(-1);
    }
    AGUICommands::eSimJPCommandEnum command = it->m_oValue;
    ++it;
    return command;
}

int AInputMap::GetNextInputMapping(AGUICommands::eSimJPCommandEnum command, CommandDoodadMap::Iterator& it)
{
    if (!it.IsValid() || command != it->m_oKey)
    {
        return 0;
    }
    int doodad = it->m_oValue;
    ++it;
    return doodad;
}

int AInputMap::FindDisplayDoodad(AGUICommands::eSimJPCommandEnum command)
{
    for (DoodadCommandMap::Iterator it(m_oDisplayDoodads); it.IsValid(); ++it)
    {
        if (command == it->m_oValue)
        {
            return it->m_oKey;
        }
    }
    return 0;
}

int AInputMap::FindDoodad(AGUICommands::eSimJPCommandEnum command)
{
    DoodadCommandMap::Iterator it(m_oCommands);
    int keyDoodad = 0;
    int mouseDoodad = 0;
    for (; it.IsValid(); ++it)
    {
        if (command == it->m_oValue)
        {
            // names: guess (two ranges of doodads that are only a second choice)
            if (it->m_oKey >= 0x10000 && it->m_oKey <= 0x1001C)
            {
                keyDoodad = it->m_oKey;
            }
            else if (it->m_oKey >= 0x20000 && it->m_oKey <= 0x20080)
            {
                mouseDoodad = it->m_oKey;
            }
            else
            {
                return it->m_oKey;
            }
        }
    }
    if (mouseDoodad)
    {
        return mouseDoodad;
    }
    if (keyDoodad)
    {
        return keyDoodad;
    }
    return 0;
}

int AInputMap::FindDoodad(const Toshi::TPCString& name)
{
    Toshi::TMap<Toshi::TPCString, int, Toshi::TPCString::Comparator>::Iterator it = m_oNamedDoodads.FindKey(name);
    if (!it.IsValid())
    {
        return -1;
    }
    return it->m_oValue;
}

Toshi::TLString AInputMap::GetMappedName(AGUICommands::eSimJPCommandEnum command)
{
    int doodad = FindDisplayDoodad(command);
    if (doodad == 0)
    {
        doodad = FindDoodad(command);
    }
    if (doodad == 0)
    {
        return Toshi::TLString();
    }
    return GetDoodadLabel(doodad);
}

Toshi::TLString AInputMap::GetDoodadLabel(int doodad)
{
    Toshi::TMap<int, Toshi::TLString, Toshi::TComparator<int> >::Iterator it = m_oDoodadLabels.FindKey(doodad);
    if (!it.IsValid())
    {
        return Toshi::TLString();
    }
    return it->m_oValue;
}

Toshi::TPCString AInputMap::GetDoodadName(int doodad)
{
    Toshi::TMap<int, Toshi::TPCString, Toshi::TComparator<int> >::Iterator it = m_oDoodadNames.FindKey(doodad);
    if (!it.IsValid())
    {
        return Toshi::TPCString();
    }
    return it->m_oValue;
}

Toshi::TArray< Toshi::TMap_TPair<AGUICommands::eSimJPCommandEnum, int, Toshi::TComparator<AGUICommands::eSimJPCommandEnum> > >::Iterator AInputMap::FindInputMapping(AGUICommands::eSimJPCommandEnum command)
{
    return m_oDoodads.FindKey(command);
}

Toshi::TArray< Toshi::TMap_TPair<int, AGUICommands::eSimJPCommandEnum, Toshi::TComparator<int> > >::Iterator AInputMap::FindInputMapping(int doodad)
{
    return m_oCommands.FindKey(doodad);
}

void AInputMap::ClearInputMapping(AGUICommands::eSimJPCommandEnum command)
{
    DoodadCommandMap::Iterator it = m_oCommands.Begin();
    while (it.IsValid())
    {
        if (command == it->m_oValue)
        {
            m_oCommands.Remove(it);
        }
        else
        {
            ++it;
        }
    }
    CommandDoodadMap::Iterator doodadIt = m_oDoodads.FindKey(command);
    while (doodadIt.IsValid())
    {
        if (command != doodadIt->m_oKey)
        {
            return;
        }
        m_oDoodads.Remove(doodadIt);
    }
}

void AInputMap::ClearInputMapping(int doodad)
{
    DoodadCommandMap::Iterator it = m_oCommands.FindKey(doodad);
    while (it.IsValid())
    {
        if (doodad != it->m_oKey)
        {
            return;
        }
        m_oCommands.Remove(it);
    }
    CommandDoodadMap::Iterator doodadIt(m_oDoodads);
    while (doodadIt.IsValid())
    {
        if (doodad == doodadIt->m_oValue)
        {
            m_oDoodads.Remove(doodadIt);
        }
        else
        {
            ++doodadIt;
        }
    }
}
