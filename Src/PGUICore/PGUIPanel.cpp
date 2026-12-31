// PGUIPanel accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "PGUIPanel.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIPanel::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIPanel::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIPanel::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIPanel::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

bool PGUIPanel::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIPanel::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIPanel::AllowsChildren() const
{
    return true;
}

bool PGUIPanel::IsEditing() const
{
    return IsState(STATE_EDITING);
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIPanel::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIPanel::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void PGUIPanel::SetEditing(bool editing)
{
    SetState(STATE_EDITING, editing);
}

void PGUIPanel::Pack()
{
    PackChildren();

    if (GetStyle() != 0)
    {
        SetComponentBBox(0, 0, 0, m_sWidth, m_sHeight);
    }

    SetValidated(true);
}

PGUIPanel::PGUIPanel(const PGUIPanel& other)
    : Toshi::TGUIWidget(other)
{
}

PGUIPanel::~PGUIPanel()
{
}

PGUIPanel* PGUIPanel::Clone() const
{
    return new PGUIPanel(*this);
}

Toshi::TClass PGUIPanel::m_sClass("PGUIPanel", &Toshi::TGUIWidget::m_sClass, PGUIPanel::CreateObject, PGUIPanel::CreateObjectInPlace,
                                  PGUIPanel::InitialiseStatic, PGUIPanel::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIPanel::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIPanel;
}

Toshi::TObject* __stdcall PGUIPanel::CreateObject()
{
    return new PGUIPanel;
}

Toshi::TClass& PGUIPanel::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIPanel::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIPanel"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Panel"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIPanel::DeinitialiseStatic()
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
