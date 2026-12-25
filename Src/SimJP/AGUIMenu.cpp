// AGUIMenu (SimJP.exe)
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AGUIMenu)

AGUIMenuItem* AGUIMenu::FindItemByCommand(const Toshi::TPCString& command, bool recursive)
{
    return GetRootItem()->FindChildItem(command, recursive);
}

void AGUIMenu::ResolveUnits()
{
    ResolveUnits(GetRootItem());
}
