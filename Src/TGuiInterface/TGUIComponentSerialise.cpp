// TGUIComponent: the names used when reading and writing components, and Serialise.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#define TGUIELEMENT_TYPE_INLINED
#include "TNewDelete.h"
#include "TGUIInterface.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIComponent.h"
#include "TGUIComponentInfo.h"
#include "TGUIElement.h"
#include "TGUIFunction.h"
#include "TGUIStyle.h"
#include "TGUIStyleParameterInfo.h"
#include "TSystem.h"

namespace Toshi {

// InitialiseStatic sets each from the string of the same name (name: from that string)
static TPCString s_oStatesName;         // "states"
static TPCString s_oStateName;          // "state"
static TPCString s_oElementName;        // "element"
static TPCString s_oParamName;          // "param"
static TPCString s_oTypeName;           // "type"
static TPCString s_oMarginLeftName;     // "marginleft"
static TPCString s_oMarginRightName;    // "marginright"
static TPCString s_oMarginTopName;      // "margintop"
static TPCString s_oMarginBottomName;   // "marginbottom"
static TPCString s_oFunctionName;       // "function"
static TPCString s_aoFunctionNames[2];  // "alpha", "size": indexed like m_apFunctions

void __stdcall TGUIComponent::InitialiseStatic()
{
    TCStringPool* pool = TSystem::GetCStringPool();
    s_oStatesName = pool->Get("states");
    s_oStateName = pool->Get("state");
    s_oElementName = pool->Get("element");
    s_oParamName = pool->Get("param");
    s_oTypeName = pool->Get("type");
    s_oMarginLeftName = pool->Get("marginleft");
    s_oMarginRightName = pool->Get("marginright");
    s_oMarginTopName = pool->Get("margintop");
    s_oMarginBottomName = pool->Get("marginbottom");
    s_oFunctionName = pool->Get("function");
    s_aoFunctionNames[0] = pool->Get("alpha");
    s_aoFunctionNames[1] = pool->Get("size");
}

// Margins of 0, empty elements and missing functions are left out
bool TGUIComponent::Serialise(PProperties* properties, TGUIStyle* style)
{
    TCStringPool* pool = TSystem::GetCStringPool();
    properties->PutProperty(s_oTypeName, PPropertyValue(GetComponentInfo()->GetComponentName()));
    if (GetMarginLeft() != 0) {
        properties->PutProperty(s_oMarginLeftName, PPropertyValue(GetMarginLeft()));
    }
    if (GetMarginRight() != 0) {
        properties->PutProperty(s_oMarginRightName, PPropertyValue(GetMarginRight()));
    }
    if (GetMarginTop() != 0) {
        properties->PutProperty(s_oMarginTopName, PPropertyValue(GetMarginTop()));
    }
    if (GetMarginBottom() != 0) {
        properties->PutProperty(s_oMarginBottomName, PPropertyValue(GetMarginBottom()));
    }

    int i;
    int elementCount = GetComponentInfo()->GetElementCount();
    TGUIElement* elements = GetElements();
    for (i = 0; i < elementCount; i++) {
        if (elements[i].GetElementType() != TGUIElement::ELEMENT_NONE) {
            PProperties* elementProperties = new PProperties;
            const TPCString& elementName = GetComponentInfo()->GetElementName(i);
            properties->PutProperty(s_oElementName, elementName, PPropertyValue(elementProperties));
            if (!elements[i].Serialise(elementProperties)) {
                return false;
            }
            int parameter = elements[i].GetParameterID();
            if (parameter >= 0) {
                elementProperties->PutProperty(s_oParamName, PPropertyValue(style->GetParameterInfo(parameter)->m_oName));
            }
        }
    }

    for (i = 0; i < 2; i++) {
        TGUIFunction* function = m_apFunctions[i];
        if (function != 0) {
            PProperties* functionProperties = new PProperties;
            properties->PutProperty(s_oFunctionName, s_aoFunctionNames[i], PPropertyValue(functionProperties));
            functionProperties->PutProperty(s_oTypeName, PPropertyValue(pool->Get(TCString(function->GetClass().GetName()))));
            if (!function->Serialise(functionProperties)) {
                return false;
            }
        }
    }
    return true;
}

bool TGUIComponent::Deserialise(const PProperties* properties, TGUIStyle* style)
{
    TSystem::GetCStringPool();
    const PPropertyValue* value = properties->GetOptionalProperty(s_oMarginLeftName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_cMarginLeft = value->GetInteger();
    }
    value = properties->GetOptionalProperty(s_oMarginRightName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_cMarginRight = value->GetInteger();
    }
    value = properties->GetOptionalProperty(s_oMarginTopName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_cMarginTop = value->GetInteger();
    }
    value = properties->GetOptionalProperty(s_oMarginBottomName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_cMarginBottom = value->GetInteger();
    }

    int i;
    int elementCount = GetComponentInfo()->GetElementCount();
    TGUIElement* elements = GetElements();
    for (i = 0; i < elementCount; i++) {
        const PPropertyValue* elementValue =
            properties->GetOptionalProperty(s_oElementName, GetComponentInfo()->GetElementName(i), PPropertyValue::TYPE_PROPS);
        if (elementValue != 0) {
            const PProperties* elementProperties = elementValue->GetProperties();
            if (elements[i].Deserialise(style->GetInterface(), elementProperties)) {
                const PPropertyValue* parameter = elementProperties->GetOptionalProperty(s_oParamName, PPropertyValue::TYPE_TPCSTRING);
                if (parameter != 0) {
                    int index = style->FindParameter(parameter->GetTPCString());
                    if (index == -1 || style->GetParameterInfo(index)->m_pType == PPropertyValue::TYPE_UNDEF) {
                        const TPCString& name = parameter->GetTPCString();
                        index = style->DeclareParameter(name, elements[i].GetParameterType());
                    } else if (elements[i].GetParameterType() != style->GetParameterInfo(index)->m_pType) {
                        style->GetInterface()->Error(TCString("TGUIComponent: Element parameter '") + parameter->GetTPCString()
                                                     + "' for element already declared in style with different type");
                        return false;
                    }
                    elements[i].SetParameter(index);
                }
            }
        }
    }

    for (i = 0; i < 2; i++) {
        const PPropertyValue* functionValue =
            properties->GetOptionalProperty(s_oFunctionName, s_aoFunctionNames[i], PPropertyValue::TYPE_PROPS);
        if (functionValue != 0) {
            const PProperties* functionProperties = functionValue->GetProperties();
            const PPropertyValue* type = functionProperties->GetRequiredProperty(s_oTypeName, PPropertyValue::TYPE_TPCSTRING);
            if (type == 0) {
                style->GetInterface()->Error(TCString("TGUIComponent: Unspecified type for function '"));
                return false;
            }
            const TClass* functionClass = TClass::Find(type->GetTPCString()->GetString(0), &TGUIFunction::m_sClass);
            if (functionClass == 0) {
                style->GetInterface()->Error(TCString("TGUIComponent: Unknown function type '")
                                             + type->GetTPCString()->GetString(0) + "'");
                return false;
            }
            TGUIFunction* function = static_cast<TGUIFunction*>(functionClass->CreateObject());
            if (!function->Deserialise(functionProperties)) {
                return false;
            }
            m_apFunctions[i] = function;
        }
    }
    return true;
}

} // namespace Toshi
