// ACheatActivator::IsMatchCheatCode: whether a cheat code appears anywhere in the commands typed so far.
#include "ACheatActivator.h"

// The typed commands are a ring buffer that starts at m_iCodeStep; the code may start at any of them
bool ACheatActivator::IsMatchCheatCode(const AGUICommands::eSimJPCommandEnum* const commands, int numCommands)
{
    bool found = false;
    if (numCommands <= m_oCommands.m_iCodeLength && numCommands > 0)
    {
        for (int start = 0; start <= m_oCommands.m_iCodeLength - numCommands; start++)
        {
            bool match = true;
            for (int i = 0; i < numCommands; i++)
            {
                if (commands[i] != m_oCommands.m_peCommands[(start + i + m_oCommands.m_iCodeStep) % m_oCommands.m_iMaxCommands])
                {
                    match = false;
                    break;
                }
            }
            if (match)
            {
                found = true;
                break;
            }
        }
    }
    return found;
}
