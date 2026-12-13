// ADirectivesList
#include <stddef.h>
#include "AActiveUnit.h"
#include "TNewDelete.h"

const ADirectiveNode* ADirectivesList::GetDirective() const
{
    if (!m_oList.IsEmpty())
    {
        return m_oList.Head();
    }
    return NULL;
}

bool ADirectivesList::IsEmpty() const
{
    return m_oList.IsEmpty();
}

void __stdcall ADirectivesList::DeinitialiseStatic()
{
}

void __stdcall ADirectivesList::InitialiseStatic()
{
}

Toshi::TClass& ADirectivesList::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall ADirectivesList::CreateObjectInPlace(void* memory)
{
    return new (memory) ADirectivesList;
}

Toshi::TObject* __stdcall ADirectivesList::CreateObject()
{
    return new ADirectivesList;
}
