// PGUIOwnerDraw accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "PGUIOwnerDraw.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIOwnerDraw::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIOwnerDraw::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIOwnerDraw::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIOwnerDraw::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

// The callback belongs to the owner of the original widget, so a clone starts without one.
PGUIOwnerDraw::PGUIOwnerDraw(const PGUIOwnerDraw& other)
    : PGUIPanel(other)
{
    m_pCallBack = 0;
}

PGUIOwnerDraw* PGUIOwnerDraw::Clone() const
{
    return new PGUIOwnerDraw(*this);
}

PGUIOwnerDraw::CallBack* PGUIOwnerDraw::GetCallBack()
{
    return m_pCallBack;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIOwnerDraw::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIOwnerDraw::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUIOwnerDraw::Serialise(PProperties* properties)
{
    if (!PGUIPanel::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIOwnerDraw::Deserialise(const PProperties* properties)
{
    if (!PGUIPanel::Deserialise(properties)) {
        return false;
    }
    return true;
}

PGUIOwnerDraw::CallBack* PGUIOwnerDraw::SetCallBack(CallBack* callBack)
{
    CallBack* previous = m_pCallBack;
    m_pCallBack = callBack;
    return previous;
}

void PGUIOwnerDraw::Pack()
{
    if (m_pCallBack) {
        m_pCallBack->Pack(this);
    }
    SetValidated(true);
}

Toshi::TClass PGUIOwnerDraw::m_sClass("PGUIOwnerDraw", &PGUIPanel::m_sClass, PGUIOwnerDraw::CreateObject, PGUIOwnerDraw::CreateObjectInPlace,
                                      PGUIOwnerDraw::InitialiseStatic, PGUIOwnerDraw::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIOwnerDraw::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIOwnerDraw;
}

Toshi::TObject* __stdcall PGUIOwnerDraw::CreateObject()
{
    return new PGUIOwnerDraw;
}

Toshi::TClass& PGUIOwnerDraw::GetClass() const
{
    return m_sClass;
}

// The owner draws the widget through its callback
void PGUIOwnerDraw::Paint(Toshi::TGUIDisplayContext* context)
{
    if (m_pCallBack != 0) {
        m_pCallBack->Paint(this, context);
    }
}

// The panel has no children to lay out; when it does not have a fixed size the callback sizes it
void PGUIOwnerDraw::Layout(short width, short height)
{
    SetLayoutValid(true);
    if (GetSizeModeHoriz() != SIZE_MODE_0 || GetSizeModeVert() != SIZE_MODE_0) {
        if (m_pCallBack != 0) {
            m_pCallBack->Layout(this);
        }
    }
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIOwnerDraw::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIPanel::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIOwnerDraw"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Owner-Draw Panel"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIPanel::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIOwnerDraw::DeinitialiseStatic()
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
