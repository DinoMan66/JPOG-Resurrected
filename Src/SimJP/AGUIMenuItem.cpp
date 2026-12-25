// AGUIMenuItem: an item of a menu.
#include "AGUIMenuItem.h"

AGUIMenuItem* AGUIMenuItem::FindChildItem(const Toshi::TPCString& command, bool recursive)
{
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = GetChildren().Begin(); it != GetChildren().End(); ++it)
    {
        AGUIMenuItem* item = static_cast<AGUIMenuItem*>(it.Get());
        if (item->GetCommand() == command)
        {
            return item;
        }
        if (recursive == true)
        {
            AGUIMenuItem* child = item->FindChildItem(command, true);
            if (child)
            {
                return child;
            }
        }
    }
    return 0;
}
