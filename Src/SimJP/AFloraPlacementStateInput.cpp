// AFloraPlacementState: the keys and buttons.
#include "AFloraPlacementState.h"

bool AFloraPlacementState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    if (event->GetEventType() == 0 || event->GetEventType() == 2)
    {
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x90)))
        {
            sm_bPaleo = !sm_bPaleo;
            UpdateContextButtons();
        }
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x8E)) && !IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(7)))
        {
            PlaceFlora(static_cast<AGUICommands::eSimJPCommandEnum>(0x8E));
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.1f);
            return true;
        }
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x8F)) && !IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(7)))
        {
            PlaceFlora(static_cast<AGUICommands::eSimJPCommandEnum>(0x8F));
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.1f);
            return true;
        }
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x7B)))
        {
            int size = m_iBrushSize + 1;
            if (size > 3)
            {
                m_iBrushSize = 1;
            }
            else
            {
                m_iBrushSize = size;
            }
            return true;
        }
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x1B)))
        {
            int size = m_iBrushSize + 1;
            if (size > 3)
            {
                m_iBrushSize = 3;
            }
            else
            {
                m_iBrushSize = size;
            }
            return true;
        }
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x1C)))
        {
            int size = m_iBrushSize - 1;
            if (size <= 0)
            {
                m_iBrushSize = 1;
            }
            else
            {
                m_iBrushSize = size;
            }
            return true;
        }
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x91)))
        {
            PlaceFlora(static_cast<AGUICommands::eSimJPCommandEnum>(0x91));
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.1f);
            return true;
        }
        if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0xB)))
        {
            if (sm_bPaleo == true)
            {
                PlaceFlora(static_cast<AGUICommands::eSimJPCommandEnum>(0x8E));
            }
            else
            {
                PlaceFlora(static_cast<AGUICommands::eSimJPCommandEnum>(0x8F));
            }
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.1f);
            return true;
        }
    }
    return AScrollingState::ProcessInput(event, inputMap);
}
