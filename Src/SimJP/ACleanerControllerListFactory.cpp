// ACleanerControllerList (SimJP.exe): creation through the class registry.
#include "AParkManager.h"
#include "TNewDelete.h"

TObject* __stdcall ACleanerControllerList::CreateObjectInPlace(void* p)
{
    return new (p) ACleanerControllerList;
}

TObject* __stdcall ACleanerControllerList::CreateObject()
{
    return new ACleanerControllerList;
}

TClass& ACleanerControllerList::GetClass() const
{
    return m_sClass;
}
