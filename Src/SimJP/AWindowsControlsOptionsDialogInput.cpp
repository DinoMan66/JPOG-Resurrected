// AWindowsControlsOptionsDialog: the control that the player presses is given to the chosen action.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "AInputMap.h"
#include "PGUITableBox.h"
#include "TCString.h"
#include "TGUIInterface.h"
#include "TInputInterface.h"

bool AWindowsControlsOptionsDialog::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    if (m_bSelecting == true)
    {
        if (event->GetEventType() != 0)
        {
            if (AGUISystem::GetGUISystem()->GetGUIInterface()->GetActionMap()->TranslateDoodadToAction(event->GetDoodad()) & 0x2000)
            {
                return true;
            }
        }
        else
        {
            RowData* row = static_cast<RowData*>(m_pTable->GetSelectedItem());
            if (!inputMap->IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(5)) &&
                !inputMap->IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(11)))
            {
                if (inputMap->GetDoodadName(event->GetDoodad())->IsEmpty())
                {
                    return true;
                }
                RemoveControl(event->GetDoodad());
                row->f57df60(m_iSelectedColumn, event->GetDoodad());
            }
            m_bSelecting = false;
            row->f57e180(m_iSelectedColumn, false);
            return true;
        }
    }
    return false;
}
