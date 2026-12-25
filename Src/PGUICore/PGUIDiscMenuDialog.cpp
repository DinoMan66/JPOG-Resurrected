// PGUIDiscMenuDialog accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "PGUIDiscMenuDialog.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIDiscMenuDialog::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIDiscMenuDialog::ms_oPropertySet;

PGUIDiscMenuDialog::PGUIDiscMenuDialog(const PGUIDiscMenuDialog& other)
    : PGUIMenuDialog(other)
{
    m_unkF4 = 0;
}

PGUIDiscMenuDialog::~PGUIDiscMenuDialog()
{
}

PGUIDiscMenuDialog* PGUIDiscMenuDialog::Clone() const
{
    return new PGUIDiscMenuDialog(*this);
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIDiscMenuDialog::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIDiscMenuDialog::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

Toshi::TGUIWidgetInfo* PGUIDiscMenuDialog::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIDiscMenuDialog::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

void PGUIDiscMenuDialog::Pack()
{
    PGUIMenuDialog::Pack();
}

bool PGUIDiscMenuDialog::Serialise(PProperties* properties)
{
    if (!PGUIMenuDialog::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIDiscMenuDialog::Deserialise(const PProperties* properties)
{
    if (!PGUIMenuDialog::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIDiscMenuDialog::OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (doodad & 0x1E00) {
        return true;
    }
    if (PGUIMenuDialog::OnButtonRelease(event, doodad) == true) {
        return true;
    }
    return false;
}

bool PGUIDiscMenuDialog::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (doodad & 0x1E00) {
        return true;
    }
    if (PGUIMenuDialog::OnButtonPress(event, doodad) == true) {
        return true;
    }
    return false;
}

Toshi::TClass PGUIDiscMenuDialog::m_sClass("PGUIDiscMenuDialog", &PGUIMenuDialog::m_sClass, PGUIDiscMenuDialog::CreateObject, PGUIDiscMenuDialog::CreateObjectInPlace,
                                           PGUIDiscMenuDialog::InitialiseStatic, PGUIDiscMenuDialog::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIDiscMenuDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIDiscMenuDialog;
}

Toshi::TObject* __stdcall PGUIDiscMenuDialog::CreateObject()
{
    return new PGUIDiscMenuDialog;
}

Toshi::TClass& PGUIDiscMenuDialog::GetClass() const
{
    return m_sClass;
}

void PGUIDiscMenuDialog::Layout(short width, short height)
{
    PGUIMenuDialog::Layout(width, height);
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIDiscMenuDialog::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIMenuDialog::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIDiscMenuDialog"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Disc Menu Dialog"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIMenuDialog::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIDiscMenuDialog::DeinitialiseStatic()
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
