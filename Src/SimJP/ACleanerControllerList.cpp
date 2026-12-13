// ACleanerControllerList (SimJP.exe)
#include "AParkManager.h"

void __stdcall ACleanerControllerList::InitialiseStatic()
{
}

void __stdcall ACleanerControllerList::DeinitialiseStatic()
{
}

ACleanerControllerList::ACleanerControllerList()
    : AActualStaffControllerList(10, true)
{
}

ACleanerControllerList::~ACleanerControllerList()
{
}
