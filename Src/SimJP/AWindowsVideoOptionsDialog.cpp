// AWindowsVideoOptionsDialog: the video options of the Windows version.
#include "ADialogClasses.h"
#include "AOptionLogic.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIListBox.h"
#include "AApplication.h"
#include "PGUIItemChangeEvent.h"
#include "TGUIValueChangeEvent.h"

extern AApplication g_oTheApp;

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
    m_bRestartNoticeShown = false;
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

static bool s_bUpdatingLists = false;       // name: guess (the lists change while Update runs)

bool AWindowsVideoOptionsDialog::OnSelection(PGUIListBox* list, Toshi::PGUIItemChangeEvent* event)
{
    if (s_bUpdatingLists == true)
    {
        return true;
    }
    int value = static_cast<ParamData*>(event->m_pItem)->m_iValue;
    AOptionLogic logic;
    bool enabled = value != 0;
    AOptionLogic::LMH level = static_cast<AOptionLogic::LMH>(value);
    if (list == m_apOptionLists[0])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(1), level);
    }
    else if (list == m_apOptionLists[1])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(2), level);
        g_oTheApp.GetRootTask()->SerialiseOptions();
        g_oTheApp.GetRootTask()->ResetOptions();
    }
    else if (list == m_apOptionLists[2])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(3), level);
    }
    else if (list == m_apOptionLists[3])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(4), level);
    }
    else if (list == m_apOptionLists[4])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(5), level);
    }
    else if (list == m_apOptionLists[5])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(7), enabled);
    }
    else if (list == m_apOptionLists[6])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(6), level);
        g_oTheApp.GetRootTask()->SerialiseOptions();
        g_oTheApp.GetRootTask()->ResetOptions();
    }
    else if (list == m_apOptionLists[7])
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(8), enabled);
    }
    s_bUpdatingLists = true;
    Update();
    s_bUpdatingLists = false;
    return true;
}

bool AWindowsVideoOptionsDialog::OnSlider(PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    if (s_bUpdatingLists == true)
    {
        return true;
    }
    AOptionLogic logic;
    if (slider == m_pBrightnessSlider)
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(10), event->m_oValue.GetFloat());
    }
    else if (slider == m_pContrastSlider)
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(11), event->m_oValue.GetFloat());
    }
    else if (slider == m_pGammaSlider)
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(12), event->m_oValue.GetFloat());
    }
    return true;
}
