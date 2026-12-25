// AWindowsVideoOptionsDialog: the video options of the Windows version.
#include "ADialogClasses.h"
#include "AOptionLogic.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIListBox.h"

AWindowsVideoOptionsDialog::ParamData* AWindowsVideoOptionsDialog::FindIndex(PGUIListBox* listBox, int value)
{
    Toshi::TNodeList<PGUIItemData>* items = listBox->GetItemData();
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = items->Begin(); it != items->End(); ++it)
    {
        ParamData* data = static_cast<ParamData*>(it.Get());
        if (value == data->m_iValue)
        {
            return data;
        }
    }
    return 0;
}

bool AWindowsVideoOptionsDialog::OnActivate()
{
    bool activated = AGameDialog::OnActivate();
    ARootTask::DeserialiseOptions();
    Update();
    m_unkD8 = false;
    m_unkD9 = false;
    AOptionLogic options;
    options.SaveOptions(m_oState);
    return activated;
}

bool AWindowsVideoOptionsDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 4:
    case 5:
    case 6:
    {
        AOptionLogic options;
        options.LoadOptions(m_oState);
        ARootTask::SerialiseOptions();
        ARootTask::ResetOptions();
        ARootStateController::GetRootStateController()->GetCurrentGameState().RemoveSelf();
        return true;
    }
    }
    return AGameDialog::ProcessCommand(command, widget);
}