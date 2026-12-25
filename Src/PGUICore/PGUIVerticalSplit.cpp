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

Toshi::TGUIWidget* PGUIVerticalSplit::GetLeftWidget() const
{
    if (GetChildCount() > 0)
    {
        return GetChildren().Head();
    }

    return 0;
}

Toshi::TGUIWidget* PGUIVerticalSplit::GetRightWidget() const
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
