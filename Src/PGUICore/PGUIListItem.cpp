// PGUIListItem accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "PGUIListItem.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIListItem::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIListItem::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIListItem::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIListItem::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

bool PGUIListItem::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIListItem::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIListItem::AcceptsFocus() const
{
    return true;
}

void PGUIListItem::SetIndex(int index)
{
    m_iIndex = index;
}

int PGUIListItem::GetIndex() const
{
    return m_iIndex;
}

void PGUIListItem::SetData(PGUIItemData* data)
{
    m_pData = data;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIListItem::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIListItem::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void PGUIListItem::Pack()
{
    if (GetStyle() != 0)
    {

        SetComponentBBox(0, 0, 0, m_sWidth, m_sHeight);
        SetComponentBBox(1, 0, 0, m_sWidth, m_sHeight);
    }

    SetValidated(true);
}

PGUIListItem::PGUIListItem(const PGUIListItem& other)
    : Toshi::TGUIWidget(other)
{
}

PGUIListItem::~PGUIListItem()
{
}

PGUIListItem* PGUIListItem::Clone() const
{
    return new PGUIListItem(*this);
}

Toshi::TClass PGUIListItem::m_sClass("PGUIListItem", &Toshi::TGUIWidget::m_sClass, PGUIListItem::CreateObject, PGUIListItem::CreateObjectInPlace,
                                     PGUIListItem::InitialiseStatic, PGUIListItem::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIListItem::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIListItem;
}

Toshi::TObject* __stdcall PGUIListItem::CreateObject()
{
    return new PGUIListItem;
}

Toshi::TClass& PGUIListItem::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIListItem::InitialiseStatic()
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
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIListItem"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("List Item"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIListItem::DeinitialiseStatic()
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
