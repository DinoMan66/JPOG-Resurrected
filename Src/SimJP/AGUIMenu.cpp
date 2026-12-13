// AGUIMenu (SimJP.exe)
#include "AGUIMenuItem.h"
#include "AGUISystem.h"

void __stdcall AGUIMenu::InitialiseStatic()
{
}

void __stdcall AGUIMenu::DeinitialiseStatic()
{
}

AGUIMenuItem* AGUIMenu::FindItemByCommand(const Toshi::TPCString& command, bool recursive)
{
    return m_pRootItem->FindChildItem(command, recursive);
}
