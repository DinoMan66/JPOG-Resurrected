// ACheatActivator: compares the last commands with the cheat codes. The functions of ACheatActivator.cpp are called out of line.
#include "ACheatActivator.h"
#include "AApplication.h"
#include "AGUIMenuItem.h"
#include "AInputMap.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

ACheatActivator::ACheatActivator()
    : m_oCommands(MAX_COMMANDS)
{
    ResetActiveCheats();
}

ACheatActivator::~ACheatActivator()
{
}

bool ACheatActivator::ProcessCheatCodeInput(AGUICommands::eSimJPCommandEnum command)
{
    if (m_oCommands.m_iCodeLength < m_oCommands.m_iMaxCommands)
    {
        m_oCommands.m_peCommands[(m_oCommands.m_iCodeStep + m_oCommands.m_iCodeLength) % m_oCommands.m_iMaxCommands] = command;
        m_oCommands.m_iCodeLength++;
    }
    else
    {
        m_oCommands.m_peCommands[m_oCommands.m_iCodeStep] = command;
        m_oCommands.m_iCodeStep = (m_oCommands.m_iCodeStep + 1) % m_oCommands.m_iMaxCommands;
    }
    for (int i = 0; i < NUM_CHEATS; i++)
    {
        if (IsMatchCheatCode(m_aAllCheats[i].m_aeCommands, m_aAllCheats[i].m_iNumCommands))
        {
            TriggerCheatPopup(static_cast<Cheats>(i));
            return true;
        }
    }
    return false;
}

// Adds every cheat that has a code to the menu.
void ACheatActivator::FillCheatMenu(AGUIMenuItem* menu)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    for (int i = 0; i < NUM_CHEATS; i++)
    {
        if (m_aAllCheats[i].m_iNumCommands > 0)
        {
            menu->AddItem(locale->GetTemporary(Toshi::TWString(m_aAllCheats[i].m_pName)), static_cast<AGUIMenuItem::ItemType>(2), 5);
        }
    }
}

bool ACheatActivator::DoMenuCommand(const Toshi::TLString& label)
{
    Toshi::TCString name(*label);
    Toshi::TSystem::GetLocale();
    for (int i = 0; i < NUM_CHEATS; i++)
    {
        if (name.Compare(m_aAllCheats[i].m_pName, -1) == 0)
        {
            ActivateCheat(static_cast<Cheats>(i));
            return true;
        }
    }
    return false;
}
