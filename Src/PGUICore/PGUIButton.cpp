// PGUIButton accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "PGUIButton.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIButton::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIButton::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIButton::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIButton::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

bool PGUIButton::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIButton::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIButton::AcceptsFocus() const
{
    return true;
}

bool PGUIButton::IsPressed() const
{
    return IsState(STATE_PRESSED);
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIButton::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIButton::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void PGUIButton::SetPressed(bool pressed)
{
    SetState(STATE_PRESSED, pressed);
}

Toshi::TObject* __stdcall PGUIButton::CreateObjectInPlace(void* memory)
{
    return 0;
}

Toshi::TObject* __stdcall PGUIButton::CreateObject()
{
    return 0;
}

Toshi::TClass PGUIButton::m_sClass("PGUIButton", &Toshi::TGUIWidget::m_sClass, PGUIButton::CreateObject, PGUIButton::CreateObjectInPlace,
                                   PGUIButton::InitialiseStatic, PGUIButton::DeinitialiseStatic, 0x10000);

Toshi::TClass& PGUIButton::GetClass() const
{
    return m_sClass;
}

PGUIButton::PGUIButton(const PGUIButton& other)
    : Toshi::TGUIWidget(other), m_oActionEmitter(this)
{
}

PGUIButton::PGUIButton()
    : m_oActionEmitter(this)
{
}

PGUIButton::~PGUIButton()
{
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIButton::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    Toshi::TGUIStateVarInfo pressed(Toshi::TSystem::GetCStringPool()->Get("Pressed"), STATE_PRESSED);
    ms_widget_info->GetStateVarSet().Add(pressed);
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIButton"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Abstract Button"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(false);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIButton::DeinitialiseStatic()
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
