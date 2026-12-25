// Z:\Toshi\Source\TGUI - TGUIStyle. The original file name is not in the binary's strings.
// Only the accessors, the class boilerplate and InitialiseStatic are written so far; the constructor is still to do.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
// The property spec header comes before the class headers: TGUIDeserialisable is still only declared
// when its Setter/Getter member pointer types are formed, so they take the 8-byte form that
// TGUIPropertySpecSimple.cpp and the binary use (InitialiseStatic passes each one as two words).
#include "TGUIPropertySpecSimple.h"
#include "PPropertyValue.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TGUIWidget.h"
#include "TSystem.h"
#include "PPropertyValue.h"
#include "TGUIComponent.h"
#include "TGUIStyleState.h"

namespace Toshi {

TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* TGUIStyle::ms_oPropertySetOrdered;
TArray<TGUIPropertySpec*>* TGUIStyle::ms_oPropertySet;

// The property and block names Deserialise and Serialise look up. InitialiseStatic sets each from the
// string of the same name; the binary exports none of them, so they are file statics (name: from that string).
static TPCString s_oTypeName;           // "type"
static TPCString s_oWidgetName;         // "widget"
static TPCString s_oNameName;           // "name"
static TPCString s_oWidgetPropName;     // "widgetprop"
static TPCString s_oComponentName;      // "component"
static TPCString s_oStateName;          // "state"
static TPCString s_oElementName;        // "element"
static TPCString s_oParamName;          // "param"
static TPCString s_oMarginLeftName;     // "marginleft"
static TPCString s_oMarginRightName;    // "marginright"
static TPCString s_oMarginTopName;      // "margintop"
static TPCString s_oMarginBottomName;   // "marginbottom"

TClass TGUIStyle::m_sClass("TGUIStyle", &TGUIDeserialisable::m_sClass, TGUIStyle::CreateObject,
                           TGUIStyle::CreateObjectInPlace, TGUIStyle::InitialiseStatic,
                           TGUIStyle::DeinitialiseStatic, 0x10000);

void TGUIStyle::Set_name_property(const PPropertyValue& value)
{
    m_oName = value.GetTPCString();
}

bool TGUIStyle::Val_margintop_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() >= 0;
}

bool TGUIStyle::Val_marginbottom_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() >= 0;
}

bool TGUIStyle::Val_marginleft_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() >= 0;
}

bool TGUIStyle::Val_marginright_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() >= 0;
}

// The component is named, the first state whose rule accepts the state bits is returned
TGUIStyleState* TGUIStyle::GetState(const TPCString& component, unsigned int stateBits) const
{
    int index = m_pWidgetInfo->GetComponentIndex(component);
    if (index < 0) {
        return 0;
    }
    return GetState(index, stateBits);
}

TGUIStyleState* TGUIStyle::GetState(int component, unsigned int stateBits) const
{
    TGUIStyleRootComponent& root = m_pRootComponents[component];
    for (TNodeList<TGUIStyleState>::Iterator it(root.Begin()); it != root.End(); ++it) {
        if (it->AppliesTo(stateBits)) {
            return it.Get();
        }
    }
    return 0;
}

// A style fits a widget when it was made for the widget's class (or the widget's own style fits)
bool TGUIStyle::IsCompatibleWith(TGUIWidget* widget)
{
    if (widget == 0) {
        return false;
    }
    if (widget->GetStyle() != 0) {
        return IsCompatibleWith(widget->GetStyle());
    }
    return m_pWidgetInfo == widget->GetWidgetInfo();
}

const TGUIStyleParameterInfo* TGUIStyle::GetParameterInfo(int index) const
{
    return &m_pParameterInfos[index];
}

const TGUIStyleParameterInfo* TGUIStyle::GetParameterInfo(const TPCString& name) const
{
    int index = FindParameter(name);
    if (index == -1) {
        return 0;
    }
    return GetParameterInfo(index);
}

int TGUIStyle::FindParameter(const TPCString& name) const
{
    if (m_ucParameterCount) {
        for (int i = 0; i < m_ucParameterCount; i++) {
            if (m_pParameterInfos[i].m_oName == name) {
                return i;
            }
        }
    }
    return -1;
}

PPropertyValue TGUIStyle::Get_margintop_property() const
{
    return PPropertyValue(m_sMarginTop);
}

void TGUIStyle::Set_margintop_property(const PPropertyValue& value)
{
    m_sMarginTop = value.GetInteger();
}

PPropertyValue TGUIStyle::Get_marginbottom_property() const
{
    return PPropertyValue(m_sMarginBottom);
}

void TGUIStyle::Set_marginbottom_property(const PPropertyValue& value)
{
    m_sMarginBottom = value.GetInteger();
}

PPropertyValue TGUIStyle::Get_marginleft_property() const
{
    return PPropertyValue(m_sMarginLeft);
}

void TGUIStyle::Set_marginleft_property(const PPropertyValue& value)
{
    m_sMarginLeft = value.GetInteger();
}

PPropertyValue TGUIStyle::Get_marginright_property() const
{
    return PPropertyValue(m_sMarginRight);
}

void TGUIStyle::Set_marginright_property(const PPropertyValue& value)
{
    m_sMarginRight = value.GetInteger();
}

bool TGUIStyle::IsWidgetStyle(const TPCString& widgetName) const
{
    return m_pWidgetInfo->GetWidgetName() == widgetName;
}

PPropertyValue TGUIStyle::GetFixedWidgetProperty(const TPCString& name) const
{
    TGUIPairNode<TPCString, PPropertyValue>* pair = FindFixedWidgetPropertyPair(name);
    if (pair != 0) {
        return pair->m_oValue;
    }
    return PPropertyValue();
}

void TGUIStyle::ApplyFixedWidgetProperties(TGUIWidget* widget)
{
    for (TNodeList<TGUIPairNode<TPCString, PPropertyValue> >::Iterator it(m_oFixedProperties.Begin());
         it != m_oFixedProperties.End();
         ++it) {
        widget->SetProperty(it->m_oKey, it->m_oValue);
    }
}

// Forgets the fixed value of a widget property
void TGUIStyle::ReleaseFixedWidgetProperty(const TPCString& name)
{
    TGUIPairNode<TPCString, PPropertyValue>* pair = FindFixedWidgetPropertyPair(name);
    if (pair != 0) {
        m_oFixedProperties.Remove(pair);
        delete pair;
    }
}

bool TGUIStyle::IsWidgetPropertyFixed(const TPCString& name) const
{
    if (FindFixedWidgetPropertyPair(name) != 0) {
        return true;
    }
    return false;
}

TGUIPairNode<TPCString, PPropertyValue>* TGUIStyle::FindFixedWidgetPropertyPair(const TPCString& name) const
{
    for (TNodeList<TGUIPairNode<TPCString, PPropertyValue> >::Iterator it(m_oFixedProperties.Begin());
         it != m_oFixedProperties.End();
         ++it) {
        if (name == it->m_oKey) {
            return it.Get();
        }
    }
    return 0;
}

bool TGUIStyle::Val_name_property() const
{
    return true;
}

PPropertyValue TGUIStyle::Get_name_property() const
{
    return PPropertyValue(m_oName);
}

TGUIStyle* TGUIStyle::Clone() const
{
    return new TGUIStyle(*this);
}

TClass& TGUIStyle::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIStyle::DeinitialiseStatic()
{
    for (TArray<TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

// The style's own properties (the name and the four margins), in the order the editor lists them, then the
// names used when reading and writing styles
void __stdcall TGUIStyle::InitialiseStatic()
{
    ms_oPropertySet = new TArray<TGUIPropertySpec*>(4, 0);
    ms_oPropertySetOrdered = new TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>;

    int sortHint = 0;
    TGUIPropertySpec* spec;

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("name"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIStyle::Set_name_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIStyle::Get_name_property),
        PPropertyValue::TYPE_TPCSTRING, false, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("marginleft"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIStyle::Set_marginleft_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIStyle::Get_marginleft_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("marginright"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIStyle::Set_marginright_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIStyle::Get_marginright_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("margintop"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIStyle::Set_margintop_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIStyle::Get_margintop_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("marginbottom"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIStyle::Set_marginbottom_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIStyle::Get_marginbottom_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    TCStringPool* pool = TSystem::GetCStringPool();
    s_oTypeName = pool->Get("type");
    s_oWidgetName = pool->Get("widget");
    s_oNameName = pool->Get("name");
    s_oWidgetPropName = pool->Get("widgetprop");
    s_oComponentName = pool->Get("component");
    s_oStateName = pool->Get("state");
    s_oElementName = pool->Get("element");
    s_oParamName = pool->Get("param");
    s_oMarginLeftName = pool->Get("marginleft");
    s_oMarginRightName = pool->Get("marginright");
    s_oMarginTopName = pool->Get("margintop");
    s_oMarginBottomName = pool->Get("marginbottom");
}

TObject* __stdcall TGUIStyle::CreateObjectInPlace(void* memory)
{
    return memory ? new (memory) TGUIStyle : 0;
}

TObject* __stdcall TGUIStyle::CreateObject()
{
    return new TGUIStyle;
}

TGUIStyle::TGUIStyle()
    : m_pInterface(0)
    , m_pRootComponents(0)
    , m_pWidgetInfo(0)
    , m_ucParameterCount(0)
    , m_pParameterInfos(0)
    , m_sMarginTop(0)
    , m_sMarginBottom(0)
    , m_sMarginLeft(0)
    , m_sMarginRight(0)
{
}

// Makes a component of the named class and adds it to the state of the root component that has the rule
TGUIComponent* TGUIStyle::CreateComponent(int index, const TPCString& className, TGUIStateRule rule)
{
    TGUIComponent* component =
        static_cast<TGUIComponent*>(TClass::Find(className->GetString(0), &TGUIComponent::m_sClass)->CreateObject());
    m_pRootComponents[index].CreateState(rule)->AddComponent(component);
    return component;
}

TGUIStyleRootComponent& TGUIStyle::GetRootComponent(int index)
{
    return m_pRootComponents[index];
}

} // namespace Toshi
