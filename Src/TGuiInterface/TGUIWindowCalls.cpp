// TGUIWindow: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TCString.h"
#include "TGUIStateVarInfo.h"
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

// The window forgets the widget: as the focus, and in every entry of the focus map
void TGUIWindow::NotifyDescendantRemoval(TGUIWidget* descendant)
{
    if (descendant == m_pFocus) {
        m_pFocus = 0;
    }
    if (descendant == m_pDefaultFocus) {
        m_pDefaultFocus = 0;
    }
    for (TArray<FocusNeighbour>::Iterator it = m_oFocusMap.Begin(); it.IsValid(); ++it) {
        const FocusNeighbour* entry = it.operator->();
        TGUIWidget* neighbour = it->m_pNeighbour;
        if (entry->m_pWidget == descendant || neighbour == descendant) {
            TArray<FocusNeighbour>::Iterator previous = it;
            --previous;
            m_oFocusMap.Remove(it.m_index);
            it = previous;
        }
    }
    TGUIWidget::NotifyDescendantRemoval(descendant);
}

// No neighbour removes the entry of the widget and the direction
void TGUIWindow::SetFocusNeighbour(TGUIWidget* widget, NeighbourDirection direction, TGUIWidget* neighbour)
{
    bool found = false;
    TArray<FocusNeighbour>::Iterator it = m_oFocusMap.FindSorted(FocusNeighbour(widget, direction, 0), found);
    if (!found) {
        if (neighbour != 0) {
            m_oFocusMap.InsertAt(it.m_index, 1);
            m_oFocusMap[it.m_index] = FocusNeighbour(widget, direction, neighbour);
        }
    } else {
        --it;
        if (neighbour != 0) {
            it->m_pNeighbour = neighbour;
        } else {
            m_oFocusMap.Remove(it.m_index);
        }
    }
}

bool TGUIWindow::SerialiseFocusMap(PProperties* properties)
{
    PProperties* focusMap = new PProperties;
    properties->PutProperty(s_oFocusMapName, PPropertyValue(focusMap));
    for (TArray<FocusNeighbour>::Iterator it = m_oFocusMap.Begin(); it.IsValid(); ++it) {
        TGUIWidget* widget = (*it).m_pWidget;
        TGUIWidget* neighbour = (*it).m_pNeighbour;
        NeighbourDirection direction = (*it).m_eDirection;
        if (widget->GetName()->IsEmpty()) {
            GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"': Source widget has no name!");
        } else if (neighbour->GetName()->IsEmpty()) {
            GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"':" + GetDirectionName(direction) + L" neighbour of widget '"
                                  + widget->GetName() + L"' does not have a name!");
        } else {
            const TPCString& directionName = GetDirectionName(direction);
            focusMap->PutProperty(widget->GetName(), directionName, PPropertyValue(neighbour->GetName()));
        }
    }
    focusMap->Sort();
    return true;
}

// A property's name is the widget and its sub name the direction; the value is the widget the focus goes to
bool TGUIWindow::DeserialiseFocusMap(const PProperties* properties)
{
    const PPropertyValue* focusMap = GetOptionalProperty(properties, s_oFocusMapName, PPropertyValue::TYPE_PROPS);
    if (focusMap != 0) {
        const PProperties* entries = focusMap->GetProperties();
        for (TQList<PProperties::PProperty>::Iterator it = entries->Begin(); it != entries->End(); ++it) {
            const PPropertyValue* value = it->GetValue();
            PPropertyName name(it->GetName());
            TGUIWidget* widget = FindNamedChild(name.GetName());
            if (widget == 0) {
                GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"': Unknown widget '" + name.GetName()
                                      + L"' found in focusmap!");
                continue;
            }
            NeighbourDirection direction = GetDirectionEnum(name.GetSubName());
            if (direction == NEIGHBOUR_DIRECTION_NONE) {
                GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"': Child widget '" + name.GetName()
                                      + L"' has illegal neighbour direction '" + name.GetSubName() + L"' in focusmap!");
                continue;
            }
            if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
                GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"': Child widget '" + name.GetName()
                                      + L"' has illegal neighbour type in focusmap!");
                continue;
            }
            TGUIWidget* neighbour = FindNamedChild(value->GetTPCString());
            if (neighbour == 0) {
                GetInterface()->Error(TCString(TWString(L"TGUIWindow '")) + GetName() + L"': Child widget '" + name.GetName()
                                      + L"' has unkown neighbour '" + value->GetTPCString() + L"' in focusmap!");
                continue;
            }
            m_oFocusMap.Add(FocusNeighbour(widget, direction, neighbour));
        }
    }
    return true;
}

// A property's name is the widget that leads and its sub name the one that follows; the value is one state or an array
bool TGUIWindow::DeserialiseStateSlaves(const PProperties* properties)
{
    const PPropertyValue* stateSlaves = GetOptionalProperty(properties, s_oStateSlavesName, PPropertyValue::TYPE_PROPS);
    if (stateSlaves != 0) {
        const PProperties* entries = stateSlaves->GetProperties();
        for (TQList<PProperties::PProperty>::Iterator it = entries->Begin(); it != entries->End(); ++it) {
            const PPropertyName& name = it->GetName();
            TGUIWidget* master = (GetName() == name.GetName()) ? this : FindNamedChild(name.GetName());
            TGUIWidget* slave = (GetName() == name.GetSubName()) ? this : FindNamedChild(name.GetSubName());
            if (master == 0) {
                GetInterface()->Error(TWString(TCString(L"TGUIWidget: Unknown child widget '") + name.GetSubName()
                                               + L"' given for master of state slave"));
                continue;
            }
            if (slave == 0) {
                GetInterface()->Error(TWString(TCString(L"TGUIWidget: Unknown child widget '") + name.GetSubName()
                                               + L"' given for slave of state master"));
                continue;
            }
            unsigned int mask = 0;
            const PPropertyValue* value = it->GetValue();
            if (value->GetType() == PPropertyValue::TYPE_TPCSTRING) {
                const TGUIStateVarInfo* info = master->GetWidgetInfo()->GetStateVarInfo(value->GetTPCString());
                if (info == 0) {
                    GetInterface()->Error(TWString(TCString(L"TGUIWidget: Unknown state '") + name.GetSubName() + L"' for state slave"));
                    continue;
                }
                mask = info->m_uiStateBits;
            } else if (value->GetType() == PPropertyValue::TYPE_ARRAY) {
                const PPropertyValueArray* states = value->GetArray();
                for (TArray<PPropertyValue>::Iterator state = states->Begin(); state.IsValid(); ++state) {
                    const PPropertyValue& stateValue = *state;
                    if (stateValue.GetType() == PPropertyValue::TYPE_TPCSTRING) {
                        const TGUIStateVarInfo* info = master->GetWidgetInfo()->GetStateVarInfo(stateValue.GetTPCString());
                        if (info != 0) {
                            mask |= info->m_uiStateBits;
                        } else {
                            GetInterface()->Error(TWString(TCString(L"TGUIWidget: Unknown state '") + name.GetSubName()
                                                           + L"' for state slave"));
                        }
                    }
                }
            } else {
                GetInterface()->Error(TWString(L"TGUIWidget: Incorrect type of 'stateslave' property"));
                continue;
            }
            master->AddStateSlave(slave, mask);
        }
    }
    return true;
}

// Called for every widget of the window: one property for each of its slaves, with an array of the state names
bool __stdcall TGUIWindow::serialise_stateslaves_callback(TGUIWidget* widget, void* data)
{
    PProperties* properties = static_cast<StateSlavesData*>(data)->m_pProperties;
    if (widget->GetName()->IsEmpty()) {
        if (!widget->GetStateSlaveList().IsEmpty()) {
            widget->GetInterface()->Error(TWString(L"TGUIWindow: Can't store slave states of widget without a name!"));
        }
        return true;
    }
    for (TDList<StateSlaveInfo, 0>::Iterator it = widget->GetStateSlaveList().Begin(); it != widget->GetStateSlaveList().End(); ++it) {
        TGUIWidget* slave = it->m_pSlave;
        unsigned int mask = it->m_uiMask;
        if (slave->GetName()->IsEmpty()) {
            widget->GetInterface()->Error(TWString(L"TGUIWindow: Can't store slave widget withou a name!"));
            continue;
        }
        PPropertyValueArray* states = new PPropertyValueArray;
        const TGUIWidgetInfo* info = slave->GetWidgetInfo();
        for (int i = 0; i < info->GetStateVarCount(); i++) {
            const TGUIStateVarInfo* state = info->GetStateVarInfo(i);
            if ((mask & state->m_uiStateBits) != 0) {
                states->Add(PPropertyValue(state->m_oName));
            }
        }
        properties->PutProperty(widget->GetName(), slave->GetName(), PPropertyValue(states));
    }
    return true;
}

} // namespace Toshi
