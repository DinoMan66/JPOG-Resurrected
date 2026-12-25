// ADinoSummaryDialog: the commands of the table, whose actions the original calls out of line.
#include "ADialogClasses.h"

bool ADinoSummaryDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x92:
        OnGotoAction();
        return true;
    case 0x3D:
        OnInfoAction();
        return true;
    }
    return AGameDialog::ProcessCommand(command, widget);
}
