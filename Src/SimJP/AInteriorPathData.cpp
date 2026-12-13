// AInteriorPathData
#include <stddef.h>
#include "TNewDelete.h"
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
