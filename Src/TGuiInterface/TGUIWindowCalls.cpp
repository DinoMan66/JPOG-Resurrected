// TGUIWindow: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
// The property spec header comes before the class headers: TGUIDeserialisable is still only declared
// when its Setter/Getter member pointer types are formed, so they take the 8-byte form that
// TGUIPropertySpecSimple.cpp and the binary use (InitialiseStatic passes each one as two words).
#include "TGUIPropertySpecSimple.h"
#include "TGUIWindow.h"
#include "TGUIWidgetInfo.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TSystem.h"
#include "PProperties.h"

namespace Toshi {

// The names used when reading and writing a window's focus map, neighbours, default focus and state slaves.
// InitialiseStatic sets each from the string of the same name; the binary exports none of them, so they are
// file statics here (name: from that string).
static TPCString s_oFocusMapName;       // L"focusmap"
static TPCString s_oNeighbourName;      // L"neighbour"
static TPCString s_oDefaultFocusName;   // L"default_focus"
static TPCString s_oStateSlavesName;    // L"stateslaves"

// A window has the widget's properties and state variables plus its default focus, and two components of its
// own. InitialiseStatic also makes the names of the six neighbour directions.
void __stdcall TGUIWindow::InitialiseStatic()
{
    ms_oPropertySet = new TArray<TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>;
    for (TArray<TGUIPropertySpec*>::Iterator it = TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    TGUIPropertySpec* spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("default_focus"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWindow::Set_default_focus_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWindow::Get_default_focus_property),
        PPropertyValue::TYPE_TPCSTRING, false, &m_sClass, 0);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetComponentNameSet().Add(TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(TSystem::GetCStringPool()->Get("border"));

    ms_widget_info->SetWidgetName(TSystem::GetCStringPool()->Get("TGUIWindow"));
    ms_widget_info->SetWidgetLabel(TSystem::GetCStringPool()->Get("Window"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(false);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    TGUIInterface::AddWidgetClass(*ms_widget_info);

    TCStringPool* pool = TSystem::GetCStringPool();
    s_oFocusMapName = pool->Get(TCString(L"focusmap"));
    s_oNeighbourName = pool->Get(TCString(L"neighbour"));
    s_oDefaultFocusName = pool->Get(TCString(L"default_focus"));
    s_oStateSlavesName = pool->Get(TCString(L"stateslaves"));

    TGUIWidget::ms_paDirectionName = new TPCString[6];
    TGUIWidget::ms_paDirectionName[0] = pool->Get("North");
    TGUIWidget::ms_paDirectionName[1] = pool->Get("East");
    TGUIWidget::ms_paDirectionName[2] = pool->Get("South");
    TGUIWidget::ms_paDirectionName[3] = pool->Get("West");
    TGUIWidget::ms_paDirectionName[4] = pool->Get("Previous");
    TGUIWidget::ms_paDirectionName[5] = pool->Get("Next");
}

// The next widget in the direction that can have the focus; gives up after 32 steps
TGUIWidget* TGUIWindow::FindFocusNeighbour(TGUIWidget* widget, NeighbourDirection direction) const
{
    TGUIWidget* neighbour = GetFocusNeighbour(widget, direction);
    int steps = 0;
    do {
        steps++;
        if (neighbour == 0 || neighbour == widget) {
            return 0;
        }
        if (neighbour->AcceptsFocus() && neighbour->CanFocus()) {
            return neighbour;
        }
        neighbour = GetFocusNeighbour(neighbour, direction);
    } while (steps < 32);
    return 0;
}

// The child that gets the focus with the window: the one chosen last, the default one or a neighbour of it
TGUIWidget* TGUIWindow::GetAutoFocus()
{
    if (m_pFocus != 0 && m_pFocus->AcceptsFocus() && m_pFocus->CanFocus()) {
        return m_pFocus;
    }
    if (m_pDefaultFocus != 0 && m_pDefaultFocus->AcceptsFocus() && m_pDefaultFocus->CanFocus()) {
        return m_pDefaultFocus;
    }
    if (m_pDefaultFocus != 0) {
        TGUIWidget* widget = FindFocusNeighbour(m_pDefaultFocus, static_cast<NeighbourDirection>(2));
        if (widget == 0) {
            widget = FindFocusNeighbour(m_pDefaultFocus, static_cast<NeighbourDirection>(0));
        }
        if (widget == 0) {
            widget = FindFocusNeighbour(m_pDefaultFocus, static_cast<NeighbourDirection>(1));
        }
        if (widget == 0) {
            widget = FindFocusNeighbour(m_pDefaultFocus, static_cast<NeighbourDirection>(3));
        }
        if (widget != 0) {
            return widget;
        }
    }
    return this;
}

bool TGUIWindow::Deserialise(const PProperties* properties)
{
    TSystem::GetCStringPool();
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    const PPropertyValue* value = properties->GetProperty(s_oDefaultFocusName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
            GetInterface()->Error(TWString(L"Incorrect type for property 'default_focus'"));
            return false;
        }
        Set_default_focus_property(*value);
    }
    if (!DeserialiseFocusMap(properties)) {
        return false;
    }
    if (!DeserialiseStateSlaves(properties)) {
        return false;
    }
    return true;
}

// What serialise_stateslaves_callback gets
struct StateSlavesData
{
    TGUIWindow* m_pWindow;          // +0x00
    PProperties* m_pProperties;     // +0x04
};

bool TGUIWindow::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties)) {
        return false;
    }
    if (m_pDefaultFocus != 0) {
        properties->PutProperty(s_oDefaultFocusName, PPropertyValue(m_pDefaultFocus->GetName()));
    }
    if (!SerialiseFocusMap(properties)) {
        return false;
    }
    PProperties* stateSlaves = new PProperties(properties);
    StateSlavesData data;
    data.m_pWindow = this;
    data.m_pProperties = stateSlaves;
    RecurseTree(0, 0, serialise_stateslaves_callback, &data);
    if (stateSlaves->IsEmpty()) {
        delete stateSlaves;
    } else {
        stateSlaves->Sort();
        properties->PutProperty(s_oStateSlavesName, PPropertyValue(stateSlaves));
    }
    return true;
}

} // namespace Toshi
