// AParkEventSystem: adds an event with up to three values.
#include "AParkEventSystem.h"
#include "PPropertyValue.h"

void AParkEventSystem::AddEvent(int type, const PPropertyValue& value, bool unk3, unsigned int unk4, float unk5)
{
    PPropertyValue values[1];
    values[0] = value;
    AddEvent(type, values, 1, unk3, unk4, unk5);
}

void AParkEventSystem::AddEvent(int type, const PPropertyValue& value1, const PPropertyValue& value2, bool unk3, unsigned int unk4, float unk5)
{
    PPropertyValue values[2];
    values[0] = value1;
    values[1] = value2;
    AddEvent(type, values, 2, unk3, unk4, unk5);
}

void AParkEventSystem::AddEvent(int type, const PPropertyValue& value1, const PPropertyValue& value2, const PPropertyValue& value3, bool unk3, unsigned int unk4, float unk5)
{
    PPropertyValue values[3];
    values[0] = value1;
    values[1] = value2;
    values[2] = value3;
    AddEvent(type, values, 3, unk3, unk4, unk5);
}
