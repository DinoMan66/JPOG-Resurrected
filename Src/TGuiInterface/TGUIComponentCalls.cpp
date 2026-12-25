// TGUIComponent: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIComponent.h"
#include "TGUIElement.h"
#include "TGUIComponentInfo.h"

namespace Toshi {

TGUIElement& TGUIComponent::GetElement(const TPCString& name)
{
    return GetElement(FindElementName(name));
}

} // namespace Toshi
