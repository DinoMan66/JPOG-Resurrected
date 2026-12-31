// PGUIPushButton accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "PGUIPushButton.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIPushButton::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIPushButton::ms_oPropertySet;

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIPushButton::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIPushButton::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void PGUIPushButton::Pack()
{
    if (GetStyle() != 0)
    {

        SetComponentBBox(0, 0, 0, m_sWidth, m_sHeight);
        SetComponentBBox(1, 0, 0, m_sWidth, m_sHeight);
        SetComponentBBox(2, 0, 0, m_sWidth, m_sHeight);
    }

    SetValidated(true);
}

PGUIPushButton::PGUIPushButton(const PGUIPushButton& other)
    : PGUIButton(other)
{
}

PGUIPushButton::~PGUIPushButton()
{
}

PGUIPushButton* PGUIPushButton::Clone() const
{
    return new PGUIPushButton(*this);
}

bool PGUIPushButton::Serialise(PProperties* properties)
{
    if (!PGUIButton::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIPushButton::Deserialise(const PProperties* properties)
{
    if (!PGUIButton::Deserialise(properties)) {
        return false;
    }
    return true;
}

Toshi::TGUIWidgetInfo* PGUIPushButton::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIPushButton::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

Toshi::TClass PGUIPushButton::m_sClass("PGUIPushButton", &PGUIButton::m_sClass, PGUIPushButton::CreateObject, PGUIPushButton::CreateObjectInPlace,
                                       PGUIPushButton::InitialiseStatic, PGUIPushButton::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIPushButton::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIPushButton;
}

Toshi::TObject* __stdcall PGUIPushButton::CreateObject()
{
    return new PGUIPushButton;
}

Toshi::TClass& PGUIPushButton::GetClass() const
{
    return m_sClass;
}

// A push button just tells its listeners it was pressed
void PGUIPushButton::DoButtonAction()
{
    Toshi::TGUIActionEvent event;
    event.m_unk0 = 0;
    m_oActionEmitter.Throw(event);
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIPushButton::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIButton::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("foreground"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("effect"));
    ms_widget_info->AddInputAction(0x1);
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIPushButton"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Push Button"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIButton::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIPushButton::DeinitialiseStatic()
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
