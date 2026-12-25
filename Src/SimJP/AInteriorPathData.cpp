// AInteriorPathData
#include <stddef.h>
#include "TNewDelete.h"
#include "BreakWhitespacedString.h"
#include <stdio.h>
#include "AInteriorPath.h"

bool AInteriorPathData::DoesHaveAnimation()
{
    return m_pAnimation != NULL;
}

void AInteriorPathData::SetFlag(AInteriorPathData::PathFlags flag, bool enable)
{
    if (enable)
    {
        m_usFlags |= flag;
    }
    else
    {
        m_usFlags &= ~flag;
    }
}

bool AInteriorPathData::GetFlag(AInteriorPathData::PathFlags flag)
{
    return (m_usFlags & flag) != 0;
}

void __stdcall AInteriorPathData::DeinitialiseStatic()
{
}

void __stdcall AInteriorPathData::InitialiseStatic()
{
}

Toshi::TClass& AInteriorPathData::GetClass() const
{
    return m_sClass;
}

const Toshi::TClass& AInteriorPathData::GetPathClass()
{
    return AInteriorPath::m_sClass;
}

Toshi::TObject* __stdcall AInteriorPathData::CreateObjectInPlace(void* memory)
{
    return new (memory) AInteriorPathData;
}

Toshi::TObject* __stdcall AInteriorPathData::CreateObject()
{
    return new AInteriorPathData;
}

void AInteriorPathData::SetNextPathList(char* text)
{
    char* next = text;
    while (BreakWhitespacedString(text, next))
    {
        int path = -1;
        sscanf(text, "%i", &path);
        m_acNextPaths[m_cNumNextPaths] = path;
        m_cNumNextPaths++;
        text = next;
    }
}
