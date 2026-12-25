// AParkEventSystem: saves and loads the events.
#include "AParkEventSystem.h"
#include "ASaveData.h"

bool AParkEventSystem::Serialise(ASaveData& data)
{
    Toshi::TCString section("ParkEvents");
    data.StartSubSection(section);
    SerialiseFolders(data);
    data.EndSubSection(section);
    return true;
}

bool AParkEventSystem::Deserialise(ASaveData& data)
{
    Toshi::TCString section("ParkEvents");
    data.StartSubSection(section);
    DeserialiseFolders(data);
    data.EndSubSection(section);
    return true;
}
