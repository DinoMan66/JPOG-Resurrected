// PGUILabel accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "PGUILabel.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUILabel::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUILabel::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUILabel::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUILabel::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

bool PGUILabel::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUILabel::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties)) {
        return false;
    }
    return true;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUILabel::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUILabel::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void PGUILabel::Pack()
{
    if (GetStyle() != 0)
    {

        SetComponentBBox(0, 0, 0, m_sWidth, m_sHeight);
        SetComponentBBox(1, 0, 0, m_sWidth, m_sHeight);
    }

    SetValidated(true);
}

PGUILabel::PGUILabel(const PGUILabel& other)
    : Toshi::TGUIWidget(other)
{
}

PGUILabel::~PGUILabel()
{
}

PGUILabel* PGUILabel::Clone() const
{
    return new PGUILabel(*this);
}

Toshi::TClass PGUILabel::m_sClass("PGUILabel", &Toshi::TGUIWidget::m_sClass, PGUILabel::CreateObject, PGUILabel::CreateObjectInPlace,
                                  PGUILabel::InitialiseStatic, PGUILabel::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUILabel::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUILabel;
}

Toshi::TObject* __stdcall PGUILabel::CreateObject()
{
    return new PGUILabel;
}

Toshi::TClass& PGUILabel::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUILabel::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("foreground"));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUILabel"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Label"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUILabel::DeinitialiseStatic()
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
