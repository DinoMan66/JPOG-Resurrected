// ARangerControllerList (SimJP.exe): creation through the class registry.
#include "AParkManager.h"
#include "TNewDelete.h"

TObject* __stdcall ARangerControllerList::CreateObjectInPlace(void* p)
{
    return new (p) ARangerControllerList;
}

TClass& ARangerControllerList::GetClass() const
{
    return m_sClass;
}
