// TGUIStyle: the parts of a style in a definition file (they call the functions for the states, TU-split rule).
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUITopLevelInfo.h"
#include "TGUIStyle.h"
#include "TGUIStyleRootComponent.h"
#include "TGUIStyleState.h"
#include "TGUIComponent.h"
#include "TGUIWidget.h"
#include "TGUIWidgetInfo.h"

namespace Toshi {

// Every component that the widget class names, with its margins and states; the ones without a block stay as they are
bool TGUIStyle::DeserialiseRootComponents(const PProperties* properties)
{
    TSystem::GetCStringPool();
    int count = m_pWidgetInfo->GetComponentCount();
    for (int i = 0; i < count; i++) {
        const PPropertyValue* value = GetOptionalProperty(properties, str_component, m_pWidgetInfo->GetComponentName(i), PPropertyValue::TYPE_PROPS);
        if (value == 0) {
            continue;
        }
        PProperties* child = value->GetProperties();
        value = GetOptionalProperty(child, str_marginleft, PPropertyValue::TYPE_INT);
        if (value != 0) {
            m_pRootComponents[i].SetMarginLeft(value->GetInteger());
        }
        value = GetOptionalProperty(child, str_marginright, PPropertyValue::TYPE_INT);
        if (value != 0) {
            m_pRootComponents[i].SetMarginRight(value->GetInteger());
        }
        value = GetOptionalProperty(child, str_margintop, PPropertyValue::TYPE_INT);
        if (value != 0) {
            m_pRootComponents[i].SetMarginTop(value->GetInteger());
        }
        value = GetOptionalProperty(child, str_marginbottom, PPropertyValue::TYPE_INT);
        if (value != 0) {
            m_pRootComponents[i].SetMarginBottom(value->GetInteger());
        }
        if (!DeserialiseStates(child, &m_pRootComponents[i])) {
            return false;
        }
    }
    return true;
}

// Margins of 0 are left out
bool TGUIStyle::SerialiseRootComponents(PProperties* properties)
{
    TSystem::GetCStringPool();
    int count = m_pWidgetInfo->GetComponentCount();
    for (int i = 0; i < count; i++) {
        TGUIStyleRootComponent* component = &m_pRootComponents[i];
        if (component->IsEmpty()) {
            continue;
        }
        PProperties* child = new PProperties;
        properties->PutProperty(str_component, m_pWidgetInfo->GetComponentName(i), PPropertyValue(child));
        if (component->GetMarginLeft() != 0) {
            child->PutProperty(str_marginleft, PPropertyValue(component->GetMarginLeft()));
        }
        if (component->GetMarginRight() != 0) {
            child->PutProperty(str_marginright, PPropertyValue(component->GetMarginRight()));
        }
        if (component->GetMarginTop() != 0) {
            child->PutProperty(str_margintop, PPropertyValue(component->GetMarginTop()));
        }
        if (component->GetMarginBottom() != 0) {
            child->PutProperty(str_marginbottom, PPropertyValue(component->GetMarginBottom()));
        }
        SerialiseStates(child, component);
    }
    return true;
}

void TGUIStyle::UpdateDependentWidgets()
{
    TNodeList<TGUIInterface::TopLevelInfo>* references = m_pInterface->FindStyleReferences(this);
    if (references != 0) {
        for (TNodeList<TGUIInterface::TopLevelInfo>::Iterator it = references->Begin(); it != references->End(); ++it) {
            it->m_pWidget->NotifyStyleChanged();
            ApplyFixedWidgetProperties(it->m_pWidget);
        }
        delete references;
    }
}

TGUIStyle::~TGUIStyle()
{
    delete[] m_pRootComponents;
    delete[] m_pParameterInfos;
}

} // namespace Toshi
