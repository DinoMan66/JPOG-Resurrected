// TGUIWidgetAction accessors. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TGUIWidgetAction.h"

namespace Toshi {

void TGUIWidgetAction::SetEnabled(bool enabled)
{
    m_bEnabled = enabled;
}

TFreeList& TGUIWidgetAction::GetFreeList()
{
    return ms_oFreelist;
}

void TGUIWidgetAction::operator delete(void* p)
{
    ms_oFreelist.Delete(p);
}

void* TGUIWidgetAction::operator new(size_t size, void* p)
{
    return p;
}

// the file and line of the debug allocation form are not used
void* TGUIWidgetAction::operator new(size_t size, char* file, int line)
{
    return ms_oFreelist.New(size);
}

} // namespace Toshi

