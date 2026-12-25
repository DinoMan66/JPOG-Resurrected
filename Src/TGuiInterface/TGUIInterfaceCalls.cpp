// TGUIInterface: a function that calls other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TNewDelete.h"

namespace Toshi {

// Makes a style of the class and adds it, unless the name is taken or the class is not a style class
TGUIStyle* TGUIInterface::NewStyleInstance(const TGUIWidgetInfo* info, const TPCString& name, const TClass* type)
{
    if (FindStyleInstance(name) != 0) {
        return 0;
    }
    TObject* object = type->CreateObject();
    if (object == 0) {
        return 0;
    }
    if (!object->IsA(TGUIStyle::m_sClass)) {
        object->Delete();
        return 0;
    }
    TGUIStyle* style = static_cast<TGUIStyle*>(object);
    style->Create(this, info, name);
    AddStyleInstance(style);
    return style;
}

} // namespace Toshi
