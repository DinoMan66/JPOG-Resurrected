// AInputMap::Load: reads the commands of the keys from a file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AInputMap.h"
#include "AApplication.h"
#include "AInputHandler.h"
#include "ARootTask.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "TInputInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

bool AInputMap::Load(const char* file, DoodadCommandMap& map)
{
    PPropertyReader reader;
    PProperties properties;
    // The keys of the four directions, for both of the sticks that the keyboard stands in for
    int stickDoodads[2][4] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    if (!reader.Load(file, properties))
    {
        return false;
    }
    Toshi::TSystem::GetCStringPool();
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties.Begin(); it != properties.End(); ++it)
    {
        const PPropertyName& name = it->GetName();
        if (name.GetSubName().GetCString().IsEmpty())
        {
            continue;
        }
        AGUICommands::eSimJPCommandEnum command = AGUICommands::FindCommand(name.GetString());
        if (command == -1)
        {
            continue;
        }
        const PPropertyValue* value = it->GetValue();
        if (value->GetType() == PPropertyValue::TYPE_TPCSTRING)
        {
            int doodad = FindDoodad(value->GetTPCString());
            if (doodad == -1)
            {
                continue;
            }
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
            map.Insert(doodad, command);
            if (&map == &m_oCommands)
            {
                m_oDoodads.Insert(command, doodad);
            }
        }
    }
    if (&map == &m_oCommands)
    {
        Toshi::TInputDeviceKeyboard* keyboard = g_oTheApp.GetRootTask()->GetInputSystem()->f667e40();
        keyboard->SetVirtStickDoodads(0, stickDoodads[0][0], stickDoodads[0][1], stickDoodads[0][2], stickDoodads[0][3]);
        keyboard->SetVirtStickDoodads(1, stickDoodads[1][0], stickDoodads[1][1], stickDoodads[1][2], stickDoodads[1][3]);
    }
    return true;
}
