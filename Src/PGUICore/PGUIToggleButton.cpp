// PGUIToggleButton accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUIToggleButton.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIToggleButton::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIToggleButton::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIToggleButton::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIToggleButton::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

bool PGUIToggleButton::IsToggled() const
{
    return IsState(STATE_TOGGLED);
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIToggleButton::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIToggleButton::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

// the "test" property is a leftover: it accepts any value, always reads true and ignores writes
bool PGUIToggleButton::Val_test_property(const PPropertyValue& value)
{
    return true;
}

PPropertyValue PGUIToggleButton::Get_test_property() const
{
    return PPropertyValue(true);
}

void PGUIToggleButton::Set_test_property(const PPropertyValue& value)
{
}

PGUIToggleButton::PGUIToggleButton(const PGUIToggleButton& other)
    : PGUIButton(other)
{
}

PGUIToggleButton::~PGUIToggleButton()
{
}

PGUIToggleButton* PGUIToggleButton::Clone() const
{
    return new PGUIToggleButton(*this);
}

bool PGUIToggleButton::Serialise(PProperties* properties)
{
    if (!PGUIButton::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIToggleButton::Deserialise(const PProperties* properties)
{
    if (!PGUIButton::Deserialise(properties)) {
        return false;
    }
    return true;
}

void PGUIToggleButton::SetToggled(bool toggled)
{
    SetState(STATE_TOGGLED, toggled);
}

Toshi::TClass PGUIToggleButton::m_sClass("PGUIToggleButton", &PGUIButton::m_sClass, PGUIToggleButton::CreateObject, PGUIToggleButton::CreateObjectInPlace,
                                         PGUIToggleButton::InitialiseStatic, PGUIToggleButton::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIToggleButton::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIToggleButton;
}

Toshi::TObject* __stdcall PGUIToggleButton::CreateObject()
{
    return new PGUIToggleButton;
}

Toshi::TClass& PGUIToggleButton::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUIToggleButton::InitialiseStatic()
{
    int sortHint = 0;
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIButton::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    Toshi::TGUIPropertySpec* spec;
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("test"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIToggleButton::Set_test_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIToggleButton::Get_test_property),
        PPropertyValue::TYPE_BOOL, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("Toggled"), STATE_TOGGLED));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("foreground"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("iconleft"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("iconright"));
    ms_widget_info->AddInputAction(0x10000);
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIToggleButton"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Toggle Button"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIButton::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIToggleButton::DeinitialiseStatic()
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
