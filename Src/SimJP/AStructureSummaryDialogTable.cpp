// AStructureSummaryDialog: a table of the buildings.
#include "AStructureSummaryDialog.h"
#include "AGUISystem.h"
#include "PGUITableBox.h"
#include "TGUIWidgetAction.h"

AStructureSummaryDialog::AStructureSummaryDialog()
    : AGameDialog("AStructureSummaryDialog", static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Initialise();
}

AStructureSummaryDialog::AStructureSummaryDialog(const char* name)
    : AGameDialog(name, static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Initialise();
}

bool AStructureSummaryDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x92:
        OnGotoAction();
        return true;
    default:
        return AGameDialog::ProcessCommand(command, widget);
    }
}
