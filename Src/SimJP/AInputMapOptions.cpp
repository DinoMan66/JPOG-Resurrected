// AInputMap: the controls in the options file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AInputMap.h"
#include "AApplication.h"
#include "AInputHandler.h"
#include "AOptions.h"
#include "ARootTask.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TInputInterface.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

// Every command has an array with the names of its keys
bool AInputMap::SerialiseOptions(AOptions& options)
{
    if (options.PutGroup("Controls"))
    {
        int i;
        for (i = 0; i < 2; i++)
        {
            options.PutOption(m_aoFlagNames[i].GetCString().GetString(0), IsFlagSet(static_cast<Flag>(i)));
        }
        for (i = 0; i < 2; i++)
        {
            options.PutOption(m_aoPropertyNames[i].GetCString().GetString(0), m_aProperties[i]);
        }

        int lastCommand = -1;
        CommandDoodadMap::Iterator it = m_oDoodads.Begin();
        PPropertyValue doodads;
        for (; it.IsValid(); ++it)
        {
            if (lastCommand != it->m_oKey)
            {
                doodads = new PPropertyValueArray(2);
                options.PutOption(AGUICommands::GetCommandName(it->m_oKey).GetCString().GetString(0), doodads);
            }
            doodads.GetArray()->Add(PPropertyValue(GetDoodadName(it->m_oValue)));
            lastCommand = it->m_oKey;
        }
        options.CloseGroup();
    }
    return true;
}

// The first two keys of the four camera directions also move the keyboard's two virtual sticks
bool AInputMap::DeserialiseOptions(AOptions& options)
{
    if (options.GetGroup("Controls"))
    {
        int i;
        for (i = 0; i < 2; i++)
        {
            bool value;
            if (options.GetOption(m_aoFlagNames[i].GetCString().GetString(0), value))
            {
                if (value)
                {
                    SetFlag(static_cast<Flag>(i));
                }
                else
                {
                    ClearFlag(static_cast<Flag>(i));
                }
            }
        }
        PPropertyValue property;
        for (i = 0; i < 2; i++)
        {
            if (options.GetOption(m_aoPropertyNames[i].GetCString().GetString(0), property))
            {
                m_aProperties[i] = property;
            }
        }

        int stickDoodads[2][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}};
        PProperties* properties = options.m_pCurrentProperties;
        for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties->Begin(); it != properties->End(); ++it)
        {
            if (it->GetValue()->GetType() != PPropertyValue::TYPE_ARRAY)
            {
                continue;
            }
            AGUICommands::eSimJPCommandEnum command = AGUICommands::FindCommand(it->GetName().GetName());
            if (command == -1)
            {
                continue;
            }
            ClearInputMapping(command);
            const PPropertyValueArray* names = it->GetValue()->GetArray();
            for (int index = 0; index < names->Count(); index++)
            {
                PPropertyValue name((*names)[index]);
                int doodad = FindDoodad(name.GetTPCString());
                if (doodad != 0)
                {
                    AddInputMapping(command, doodad, static_cast<Toshi::TInputInterface::EventType>(0));
                    switch (command)
                    {
                    case 0x1F:
                        if (stickDoodads[0][0] == 0)
                        {
                            stickDoodads[0][0] = doodad;
                        }
                        else if (stickDoodads[1][0] == 0)
                        {
                            stickDoodads[1][0] = doodad;
                        }
                        break;
                    case 0x20:
                        if (stickDoodads[0][1] == 0)
                        {
                            stickDoodads[0][1] = doodad;
                        }
                        else if (stickDoodads[1][1] == 0)
                        {
                            stickDoodads[1][1] = doodad;
                        }
                        break;
                    case 0x21:
                        if (stickDoodads[0][2] == 0)
                        {
                            stickDoodads[0][2] = doodad;
                        }
                        else if (stickDoodads[1][2] == 0)
                        {
                            stickDoodads[1][2] = doodad;
                        }
                        break;
                    case 0x22:
                        if (stickDoodads[0][3] == 0)
                        {
                            stickDoodads[0][3] = doodad;
                        }
                        else if (stickDoodads[1][3] == 0)
                        {
                            stickDoodads[1][3] = doodad;
                        }
                        break;
                    }
                }
            }
        }

        Toshi::TInputDeviceKeyboard* keyboard = g_oTheApp.GetRootTask()->GetInputSystem()->f667e40();
        keyboard->SetVirtStickDoodads(0, stickDoodads[0][0], stickDoodads[0][1], stickDoodads[0][2], stickDoodads[0][3]);
        keyboard->SetVirtStickDoodads(1, stickDoodads[1][0], stickDoodads[1][1], stickDoodads[1][2], stickDoodads[1][3]);
        options.CloseGroup();
    }
    return true;
}
