// TGUIWindow: the copy constructor and writing the focus map. The widgets of the map are known by their names.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIInterface.h"
#include "TGUIWindow.h"

namespace Toshi {


// The children are copies already (TGUIWidget), so the entries of the focus map are looked up again among them
TGUIWindow::TGUIWindow(const TGUIWindow& other) : TGUIWidget(other), m_pDefaultFocus(0), m_oFocusMap(other.m_oFocusMap)
{
    if (other.m_pDefaultFocus != 0) {
        m_pDefaultFocus = FindNamedChild(other.m_pDefaultFocus->GetName());
    }
    for (TArray<FocusNeighbour>::Iterator it = other.m_oFocusMap.Begin(); it.IsValid(); ++it) {
        TGUIWidget* widget = (*it).m_pWidget;
        TGUIWidget* neighbour = (*it).m_pNeighbour;
        NeighbourDirection direction = (*it).m_eDirection;
        if (widget->GetName().GetCString().IsEmpty()) {
            GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"': Source widget has no name!");
        } else if (neighbour->GetName().GetCString().IsEmpty()) {
            GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"':" + GetDirectionName(direction) + L" neighbour of widget '"
                                  + widget->GetName() + L"' does not have a name!");
        } else {
            TGUIWidget* child = FindNamedChild(widget->GetName());
            SetFocusNeighbour(child, direction, FindNamedChild(neighbour->GetName()));
        }
    }
    RecurseTree(0, 0, clone_stateslaves_callback, this);
}

} // namespace Toshi
