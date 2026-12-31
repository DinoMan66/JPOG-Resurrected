// AGfxTuneStrata: the commands of the context buttons.
#include "ARegisteredClasses.h"

void AGfxTuneStrata::OnActivate()
{
    AScrollingState::OnActivate();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0xA0), static_cast<AGUICommands::eSimJPCommandEnum>(0x9F), static_cast<AGUICommands::eSimJPCommandEnum>(0xA1));
    m_uiSelected = 0;
}

// Commands 0xA0 and 0xA1 step through the values, 0xA2 to 0xA5 change the selected one
bool AGfxTuneStrata::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x9F:
        // printed the 12 values once: nothing of that is left in the release build
        for (int i = 0; i < 12; i++)
        {
            switch (i)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                break;
            }
        }
        return true;
    case 0xA2:
        IncVal(0.5f);
        return true;
    case 0xA3:
        IncVal(-0.5f);
        return true;
    case 0xA4:
        IncVal(0.02f);
        return true;
    case 0xA5:
        IncVal(-0.02f);
        return true;
    case 0xA0:
        if (m_uiSelected > 0)
        {
            m_uiSelected--;
        }
        return true;
    case 0xA1:
        if (m_uiSelected < 11)
        {
            m_uiSelected++;
        }
        return true;
    }
    return AScrollingState::ProcessCommand(command, widget);
}
