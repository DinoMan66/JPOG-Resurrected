// AWindowsControlsOptionsDialog: the Accept button, which puts the table of controls into the input map and saves the options.
#include "ADialogClasses.h"
#include "AApplication.h"
#include "AInputHandler.h"
#include "AInputMap.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUISliderBar.h"
#include "PGUITableBox.h"
#include "PGUIToggleButton.h"
#include "PPropertyValue.h"
#include "AOptions.h"
#include "TInputInterface.h"

extern AApplication g_oTheApp;

bool __stdcall AWindowsControlsOptionsDialog::OnAcceptButtonAction(AWindowsControlsOptionsDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    AOptions* options = g_oTheApp.GetRootTask()->GetOptions();
    AInputMap* map = g_oTheApp.GetRootTask()->GetInputSystem()->f667e20();
    map->SetFlag(2, dialog->m_pInvertButton->IsToggled());
    map->SetFlag(1, dialog->m_pUnk6C->IsToggled());
    map->SetProperty(static_cast<AInputMap::Property>(0), PPropertyValue(dialog->m_pSensitivitySlider->GetCurrentValue()));

    // The keys of the four movement commands (0x1F to 0x22) also steer the keyboard's two virtual sticks, one for each column.
    int stickKeys[2][4] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    for (Toshi::TNodeList<PGUIRowData>::Iterator it = dialog->m_pTable->GetItemData()->Begin(); it != dialog->m_pTable->GetItemData()->End(); ++it)
    {
        RowData* row = static_cast<RowData*>(it.Get());
        int command = row->m_unk1C;
        map->ClearInputMapping(static_cast<AGUICommands::eSimJPCommandEnum>(command));
        // The keys of command 0xB also give commands 3 and 0x71.
        if (command == 0xB)
        {
            for (int i = 0; i < 2; i++)
            {
                if (row->m_aiControls[i] != 0)
                {
                    map->AddInputMapping(static_cast<AGUICommands::eSimJPCommandEnum>(3), row->m_aiControls[i], static_cast<Toshi::TInputInterface::EventType>(0));
                }
            }
            for (int j = 0; j < 2; j++)
            {
                if (row->m_aiControls[j] != 0)
                {
                    map->AddInputMapping(static_cast<AGUICommands::eSimJPCommandEnum>(0x71), row->m_aiControls[j], static_cast<Toshi::TInputInterface::EventType>(0));
                }
            }
        }
        for (int column = 0; column < 2; column++)
        {
            int control = row->m_aiControls[column];
            if (control != 0)
            {
                map->AddInputMapping(static_cast<AGUICommands::eSimJPCommandEnum>(command), control, static_cast<Toshi::TInputInterface::EventType>(0));
                switch (command)
                {
                case 0x1F:
                    if (stickKeys[column][0] == 0)
                    {
                        stickKeys[column][0] = control;
                    }
                    break;
                case 0x20:
                    if (stickKeys[column][1] == 0)
                    {
                        stickKeys[column][1] = control;
                    }
                    break;
                case 0x21:
                    if (stickKeys[column][2] == 0)
                    {
                        stickKeys[column][2] = control;
                    }
                    break;
                case 0x22:
                    if (stickKeys[column][3] == 0)
                    {
                        stickKeys[column][3] = control;
                    }
                    break;
                }
            }
        }
    }

    Toshi::TInputDeviceKeyboard* keyboard = g_oTheApp.GetRootTask()->GetInputSystem()->f667e40();
    keyboard->SetVirtStickDoodads(0, stickKeys[0][0], stickKeys[0][1], stickKeys[0][2], stickKeys[0][3]);
    keyboard->SetVirtStickDoodads(1, stickKeys[1][0], stickKeys[1][1], stickKeys[1][2], stickKeys[1][3]);
    map->SerialiseOptions(*options);
    map->DeserialiseOptions(*options);
    ARootStateController::GetRootStateController()->GetCurrentGameState().RemoveSelf();
    return true;
}
