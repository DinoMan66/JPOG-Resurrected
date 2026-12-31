// TGUIStyle: the states of a part and the widget properties of a style in a definition file.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#define TGUIPROPERTYSPEC_ENUMNAME_INLINED
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TGUIStyleRootComponent.h"
#include "TGUIStyleState.h"
#include "TGUIComponent.h"
#include "TGUIWidget.h"
#include "TGUIWidgetInfo.h"

namespace Toshi {

// One state block for each combination of state variables; a variable that a block leaves out does not matter to it
bool TGUIStyle::DeserialiseStates(const PProperties* properties, TGUIStyleRootComponent* component)
{
    int count = m_pWidgetInfo->GetStateVarCount();
    TQList<PProperties::PProperty>::Iterator it = properties->Begin();
    const PProperties::PProperty* property = properties->FindProperty(str_state, it);
    while (property != 0) {
        const PPropertyValue* value = property->GetValue();
        if (!value->IsType(PPropertyValue::TYPE_PROPS)) {
            GetInterface()->Error(TCString().Format("TGUIStyle: Incorrect type of 'state' property"));
            return false;
        }
        PProperties* child = value->GetProperties();
        TGUIStateRule rule;
        for (int i = 0; i < count; i++) {
            const TGUIStateVarInfo* info = m_pWidgetInfo->GetStateVarInfo(i);
            const PPropertyValue* flag = GetOptionalProperty(child, info->m_oName, PPropertyValue::TYPE_BOOL);
            if (flag != 0) {
                bool on = flag->GetBoolean();
                rule.m_uiMask |= info->m_uiStateBits;
                if (on) {
                    rule.m_uiValue |= info->m_uiStateBits;
                }
            }
        }
        if (!DeserialiseComponents(child, component->CreateState(rule)->GetComponents())) {
            return false;
        }
        property = properties->FindProperty(str_state, it);
    }
    return true;
}

// States without components are left out
bool TGUIStyle::SerialiseStates(PProperties* properties, TGUIStyleRootComponent* component)
{
    int count = m_pWidgetInfo->GetStateVarCount();
    for (TNodeList<TGUIStyleState>::Iterator it = component->Begin(); it != component->End(); ++it) {
        TNodeList<TGUIComponent>& components = it->GetComponents();
        if (components.IsEmpty()) {
            continue;
        }
        PProperties* child = new PProperties;
        properties->PutProperty(str_state, PPropertyValue(child));
        TGUIStateRule rule;
        it->GetStateRule(rule);
        for (int i = 0; i < count; i++) {
            const TGUIStateVarInfo* info = m_pWidgetInfo->GetStateVarInfo(i);
            if (rule.m_uiMask & info->m_uiStateBits) {
                child->PutProperty(info->m_oName, PPropertyValue((info->m_uiStateBits & rule.m_uiValue) != 0));
            }
        }
        SerialiseComponents(child, components);
    }
    return true;
}

// The widget properties that the style fixes. The value of an enumeration is written as its name
bool TGUIStyle::DeserialiseWidgetProps(const PProperties* properties)
{
    TSystem::GetCStringPool();
    const PPropertyValue* value = GetOptionalProperty(properties, str_widgetprop, PPropertyValue::TYPE_PROPS);
    if (value == 0) {
        return true;
    }
    PProperties* child = value->GetProperties();
    for (int i = 0; i < m_pWidgetInfo->GetPropertyCount(); i++) {
        const TGUIPropertySpec* spec = m_pWidgetInfo->GetPropertyInfo(i);
        if (spec->IsEnumerated()) {
            value = GetOptionalProperty(child, spec->GetName(), PPropertyValue::TYPE_TPCSTRING);
            if (value != 0) {
                SetFixedWidgetProperty(spec->GetName(), PPropertyValue(spec->GetEnumValue(value->GetTPCString())));
            }
        } else {
            value = GetOptionalProperty(child, spec->GetName(), spec->GetType());
            if (value != 0) {
                SetFixedWidgetProperty(spec->GetName(), *value);
            }
        }
    }
    return true;
}

// Writes the name, the class of the widgets, the names of the parameters, the components and the fixed properties
bool TGUIStyle::Serialise(PProperties* properties)
{
    if (!TGUIDeserialisable::Serialise(properties)) {
        return false;
    }
    properties->PutProperty(str_name, PPropertyValue(m_oName));
    properties->PutProperty(str_widget, PPropertyValue(m_pWidgetInfo->GetWidgetName()));
    if (m_ucParameterCount > 0) {
        PPropertyValueArray* names = new PPropertyValueArray(m_ucParameterCount);
        for (int i = 0; i < m_ucParameterCount; i++) {
            names->Add(*new PPropertyValue(m_pParameterInfos[i].m_oName));
        }
        properties->PutProperty(str_param, PPropertyValue(names));
    }
    if (!SerialiseRootComponents(properties)) {
        return false;
    }
    if (SerialiseWidgetProps(properties)) {
        return true;
    }
    return false;
}

// The value of an enumeration is written as its name
bool TGUIStyle::SerialiseWidgetProps(PProperties* properties)
{
    if (m_oFixedProperties.IsEmpty()) {
        return true;
    }
    PProperties* widgetProperties = new PProperties;
    properties->PutProperty(str_widgetprop, PPropertyValue(widgetProperties));
    for (TNodeList<TGUIPairNode<TPCString, PPropertyValue> >::Iterator it = m_oFixedProperties.Begin(); it != m_oFixedProperties.End(); ++it) {
        const TGUIPropertySpec* spec = m_pWidgetInfo->GetPropertyInfo(it->m_oKey);
        if (spec->IsEnumerated()) {
            widgetProperties->PutProperty(it->m_oKey, PPropertyValue(spec->GetEnumName(it->m_oValue.GetInteger())));
        } else {
            widgetProperties->PutProperty(it->m_oKey, it->m_oValue);
        }
    }
    return true;
}

} // namespace Toshi
