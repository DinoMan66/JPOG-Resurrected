// PGUIVerticalSplit accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUIVerticalSplit.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"
#include "TGUIStyle.h"
#include "TMath.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIVerticalSplit::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIVerticalSplit::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIVerticalSplit::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIVerticalSplit::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIVerticalSplit::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIVerticalSplit::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

inline Toshi::TGUIWidget* PGUIVerticalSplit::GetLeftWidget() const   // inline: Pack reads it in place; still exported
{
    if (GetChildCount() > 0)
    {
        return GetChildren().Head();
    }

    return 0;
}

inline Toshi::TGUIWidget* PGUIVerticalSplit::GetRightWidget() const
{
    if (GetChildCount() >= 2)
    {
        return GetChildren().Head()->Next();
    }

    return 0;
}

bool PGUIVerticalSplit::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIVerticalSplit::Serialise(PProperties* properties)
{
    if (!PGUIPanel::Serialise(properties)) {
        return false;
    }
    return true;
}

PGUIVerticalSplit* PGUIVerticalSplit::Clone() const
{
    return new PGUIVerticalSplit(*this);
}

PPropertyValue PGUIVerticalSplit::Get_stretchright_property() const
{
    return PPropertyValue(m_fStretchRight);
}

void PGUIVerticalSplit::Set_stretchright_property(const PPropertyValue& value)
{
    m_fStretchRight = value.GetFloat();
}

PPropertyValue PGUIVerticalSplit::Get_stretchleft_property() const
{
    return PPropertyValue(m_fStretchLeft);
}

void PGUIVerticalSplit::Set_stretchleft_property(const PPropertyValue& value)
{
    m_fStretchLeft = value.GetFloat();
}

PGUIVerticalSplit::PGUIVerticalSplit(const PGUIVerticalSplit& other)
    : PGUIPanel(other)
{
    m_fStretchLeft = other.m_fStretchLeft;
    m_fStretchRight = other.m_fStretchRight;
}

bool PGUIVerticalSplit::Val_stretchleft_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT) && value.GetFloat() >= 0.0f;
}

Toshi::TClass PGUIVerticalSplit::m_sClass("PGUIVerticalSplit", &PGUIPanel::m_sClass, PGUIVerticalSplit::CreateObject, PGUIVerticalSplit::CreateObjectInPlace,
                                          PGUIVerticalSplit::InitialiseStatic, PGUIVerticalSplit::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIVerticalSplit::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIVerticalSplit;
}

Toshi::TObject* __stdcall PGUIVerticalSplit::CreateObject()
{
    return new PGUIVerticalSplit;
}

Toshi::TClass& PGUIVerticalSplit::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUIVerticalSplit::InitialiseStatic()
{
    int sortHint = 0;
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    Toshi::TGUIPropertySpec* spec;
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("stretchleft"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIVerticalSplit::Set_stretchleft_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIVerticalSplit::Get_stretchleft_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("stretchright"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIVerticalSplit::Set_stretchright_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIVerticalSplit::Get_stretchright_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("splitter"));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIVerticalSplit"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Vertical Splitter"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIVerticalSplit::DeinitialiseStatic()
{
    delete ms_widget_info;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

// The space that the two widgets leave free goes to them in the ratio of their stretch factors.
void PGUIVerticalSplit::Pack()
{
    Toshi::TGUIWidget* left = GetLeftWidget();
    Toshi::TGUIWidget* right = GetRightWidget();
    int leftWidth = 64;
    int rightWidth = 64;
    if (left != 0) {
        leftWidth = left->GetWidth();
    }
    if (right != 0) {
        rightWidth = right->GetWidth();
    }
    int splitterWidth = 0;
    int splitterHeight = 0;
    if (GetStyle() != 0) {
        GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), splitterWidth, splitterHeight);
    }
    int space = GetWidth() - (splitterWidth + leftWidth + rightWidth);
    float stretch = m_fStretchLeft + m_fStretchRight;
    if (stretch == 0.0f) {
        leftWidth += space / 2;
    } else {
        leftWidth = (int)Toshi::TMath::Floor(leftWidth + space * (m_fStretchLeft / stretch));
    }
    rightWidth = GetWidth() - splitterWidth - leftWidth;
    if (left != 0) {
        left->SetSize(leftWidth, GetHeight());
        left->SetPosition(0, 0);
    }
    if (right != 0) {
        right->SetSize(rightWidth, GetHeight());
        right->SetPosition(leftWidth + splitterWidth, 0);
    }
    if (GetStyle() != 0) {
        SetComponentBBox(0, 0, 0, GetWidth(), GetHeight());
        SetComponentBBox(1, leftWidth, 0, splitterWidth, GetHeight());
    }
    if (left != 0) {
        left->Pack();
    }
    if (right != 0) {
        right->Pack();
    }
}
