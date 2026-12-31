// TGUIStyle: what a style does with the components of its states.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "PProperties.h"
#include "TGUIStyle.h"
#include "TGUIComponent.h"
#include "TGUIComponentCache.h"
#include "TGUIPropertySpec.h"
#include "TGUIStyleParameterInfo.h"
#include "TGUIStyleRootComponent.h"
#include "TGUIStyleState.h"
#include "TGUIWidget.h"
#include "TGUIWidgetInfo.h"
#include "TCString.h"
#include "TGUIInterface.h"

namespace Toshi {

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

void TGUIStyle::Create(TGUIInterface* gui, const TGUIWidgetInfo* info, const TPCString& name)
{
    m_pInterface = gui;
    m_pWidgetInfo = info;
    m_oName = name;
    m_pRootComponents = new TGUIStyleRootComponent[m_pWidgetInfo->GetComponentCount()];
}

// The largest component of all the states, plus the margins of the part
bool TGUIStyle::GetComponentPreferredSize(int component, PPropertyValue* parameters, int& width, int& height)
{
    width = 0;
    height = 0;
    TNodeList<TGUIStyleState>& states = m_pRootComponents[component].GetStates();
    for (TNodeList<TGUIStyleState>::Iterator state = states.Begin(); state != states.End(); ++state) {
        for (TNodeList<TGUIComponent>::Iterator it = state->GetComponents().Begin(); it != state->GetComponents().End(); ++it) {
            int componentWidth;
            int componentHeight;
            it->GetPreferredSize(parameters, componentWidth, componentHeight, -1, -1);
            width = Max(width, componentWidth);
            height = Max(height, componentHeight);
        }
    }
    width += m_pRootComponents[component].GetMarginLeft() + m_pRootComponents[component].GetMarginRight();
    height += m_pRootComponents[component].GetMarginTop() + m_pRootComponents[component].GetMarginBottom();
    return true;
}

bool TGUIStyle::GetComponentPreferredSize(int component, PPropertyValue* parameters, int& width, int& height, short maxWidth, short maxHeight, bool& valid)
{
    width = 0;
    height = 0;
    valid = true;
    TNodeList<TGUIStyleState>& states = m_pRootComponents[component].GetStates();
    for (TNodeList<TGUIStyleState>::Iterator state = states.Begin(); state != states.End(); ++state) {
        for (TNodeList<TGUIComponent>::Iterator it = state->GetComponents().Begin(); it != state->GetComponents().End(); ++it) {
            int componentWidth;
            int componentHeight;
            valid &= it->GetPreferredSize(parameters, componentWidth, componentHeight, maxWidth, maxHeight);
            width = Max(width, componentWidth);
            height = Max(height, componentHeight);
        }
    }
    width += m_pRootComponents[component].GetMarginLeft() + m_pRootComponents[component].GetMarginRight();
    height += m_pRootComponents[component].GetMarginTop() + m_pRootComponents[component].GetMarginBottom();
    return true;
}

// The index of the parameter, which is added when the style does not have it yet; -1 when there is no room for it
int TGUIStyle::DeclareParameter(const TPCString& name, const TClass* type)
{
    int index = FindParameter(name);
    if (index == -1) {
        if (!SetParameterCount(m_ucParameterCount + 1)) {
            return -1;
        }
        index = m_ucParameterCount - 1;
        m_pParameterInfos[index].m_oName = name;
        m_pParameterInfos[index].m_pPropertySpec->SetName(name);
    }
    m_pParameterInfos[index].m_pType = type;
    m_pParameterInfos[index].m_pPropertySpec->SetType(type);
    UpdateDependentWidgets();
    return index;
}

bool TGUIStyle::IsReferencingTextureSection(const TGUITextureSection* section) const
{
    for (int i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
        TNodeList<TGUIStyleState>& states = m_pRootComponents[i].GetStates();
        for (TNodeList<TGUIStyleState>::Iterator state = states.Begin(); state != states.End(); ++state) {
            for (TNodeList<TGUIComponent>::Iterator it = state->GetComponents().Begin(); it != state->GetComponents().End(); ++it) {
                if (it->IsReferencingTextureSection(section) == true) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool TGUIStyle::IsReferencingFont(const TGUIFont* font) const
{
    for (int i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
        TNodeList<TGUIStyleState>& states = m_pRootComponents[i].GetStates();
        for (TNodeList<TGUIStyleState>::Iterator state = states.Begin(); state != states.End(); ++state) {
            for (TNodeList<TGUIComponent>::Iterator it = state->GetComponents().Begin(); it != state->GetComponents().End(); ++it) {
                if (it->IsReferencingFont(font) == true) {
                    return true;
                }
            }
        }
    }
    return false;
}

void TGUIStyle::SetFixedWidgetProperty(const TPCString& name, const PPropertyValue& value)
{
    TGUIPairNode<TPCString, PPropertyValue>* pair = FindFixedWidgetPropertyPair(name);
    if (pair != 0) {
        pair->m_oValue = value;
    } else {
        m_oFixedProperties.InsertTail(new TGUIPairNode<TPCString, PPropertyValue>(name, value));
    }
    UpdateDependentWidgets();
}

// Whether the point is on one of the parts that the state shows, inside the margins of the part
bool TGUIStyle::HitTest(TGUIWidget* widget, int x, int y, unsigned int state, PPropertyValue* parameters, TGUIComponentCache* caches)
{
    for (int i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
        if (GetState(i, state) != 0) {
            TGUIRectangle rect = caches[i].m_oBBox;
            rect.m_iX += m_pRootComponents[i].GetMarginLeft();
            rect.m_iY += m_pRootComponents[i].GetMarginTop();
            rect.m_iWidth -= m_pRootComponents[i].GetMarginLeft() + m_pRootComponents[i].GetMarginRight();
            rect.m_iHeight -= m_pRootComponents[i].GetMarginTop() + m_pRootComponents[i].GetMarginBottom();
            if (rect.Contains(x, y)) {
                return true;
            }
        }
    }
    return false;
}

void TGUIStyle::Paint(TGUIDisplayContext* context, TGUIWidget* widget, unsigned int state, PPropertyValue* parameters, TGUIComponentCache* caches)
{
    for (int i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
        TGUIStyleState* styleState = GetState(i, state);
        if (styleState != 0) {
            TGUIComponentCache* cache = &caches[i];
            TGUIRectangle rect = cache->m_oBBox;
            rect.m_iX += m_pRootComponents[i].GetMarginLeft();
            rect.m_iY += m_pRootComponents[i].GetMarginTop();
            rect.m_iWidth -= m_pRootComponents[i].GetMarginLeft() + m_pRootComponents[i].GetMarginRight();
            rect.m_iHeight -= m_pRootComponents[i].GetMarginTop() + m_pRootComponents[i].GetMarginBottom();
            for (TNodeList<TGUIComponent>::Iterator it = styleState->GetComponents().Begin(); it != styleState->GetComponents().End(); ++it) {
                it->Paint(context, parameters, rect, cache);
            }
        }
    }
}

bool TGUIStyle::SerialiseComponents(PProperties* properties, TNodeList<TGUIComponent>& components)
{
    for (TNodeList<TGUIComponent>::Iterator it = components.Begin(); it != components.End(); ++it) {
        PProperties* child = new PProperties;
        properties->PutProperty(str_component, PPropertyValue(child));
        it->Serialise(child, this);
    }
    return true;
}

// Creates the components of the "component" properties and puts them into the list
bool TGUIStyle::DeserialiseComponents(const PProperties* properties, TNodeList<TGUIComponent>& components)
{
    TQList<PProperties::PProperty>::Iterator it = properties->Begin();
    const PProperties::PProperty* property = properties->FindProperty(str_component, it);
    while (property != 0) {
        if (!property->GetValue()->IsType(PPropertyValue::TYPE_PROPS)) {
            GetInterface()->Error(TCString().Format("TGUIStyle: Incorrect type of 'component' property"));
            return false;
        }
        const PProperties* componentProperties = property->GetValue()->GetProperties();
        const PPropertyValue* type = componentProperties->GetRequiredProperty(str_type, PPropertyValue::TYPE_TPCSTRING);
        if (type == 0) {
            GetInterface()->Error(TCString("TGUIStyle: Unspecified component class!"));
            return false;
        }
        const TClass* componentClass = TClass::Find(type->GetTPCString()->GetString(0), 0);
        if (componentClass == 0) {
            GetInterface()->Error(TCString("TGUIStyle: Unknown component class '") + type->GetTPCString() + "'");
            return false;
        }
        TGUIComponent* component = static_cast<TGUIComponent*>(componentClass->CreateObject());
        component->Deserialise(componentProperties, this);
        components.InsertTail(component);
        property = properties->FindProperty(str_component, it);
    }
    return true;
}

} // namespace Toshi
