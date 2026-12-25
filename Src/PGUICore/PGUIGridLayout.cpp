// PGUIGridLayout accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUIGridLayout.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUILayoutInfo.h"
#include "TGUIPropertySpec.h"
#include "TMath.h"
#include "TSystem.h"
#include "TGUIInterface.h"

int PGUIGridLayout::GetNumCOls() const
{
    return m_sNumCols;
}

int PGUIGridLayout::GetNumRows() const
{
    return m_sNumRows;
}

void PGUIGridLayout::SetNumRows(int rows)
{
    m_sNumRows = rows;
}

void PGUIGridLayout::SetNumCols(int columns)
{
    m_sNumCols = columns;
}

PPropertyValue PGUIGridLayout::Get_rows_property() const
{
    return PPropertyValue((int)m_sNumRows);
}

PPropertyValue PGUIGridLayout::Get_columns_property() const
{
    return PPropertyValue((int)m_sNumCols);
}

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIGridLayout::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIGridLayout::ms_oPropertySet;
Toshi::TGUILayoutInfo* PGUIGridLayout::ms_layout_info;

PGUIGridLayout::PGUIGridLayout()
{
    m_sNumRows = 1;
    m_sNumCols = 1;
    m_pLayoutInfo = ms_layout_info;
}

PGUIGridLayout::PGUIGridLayout(const PGUIGridLayout& other)
    : PGUILayoutManager(other)
{
    m_sNumRows = other.m_sNumRows;
    m_sNumCols = other.m_sNumCols;
    m_pLayoutInfo = ms_layout_info;
}

PGUIGridLayout* PGUIGridLayout::Clone() const
{
    return new (tmalloc(sizeof(PGUIGridLayout), 0, -1)) PGUIGridLayout(*this);
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIGridLayout::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIGridLayout::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUIGridLayout::Serialise(PProperties* properties)
{
    if (!TGUILayoutManager::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIGridLayout::Deserialise(const PProperties* properties)
{
    if (!TGUILayoutManager::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIGridLayout::Val_columns_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() > 0;
}

void PGUIGridLayout::Set_columns_property(const PPropertyValue& value)
{
    m_sNumCols = Toshi::TMath::Min(16, Toshi::TMath::Max(1, value.GetInteger()));
}

void PGUIGridLayout::Set_rows_property(const PPropertyValue& value)
{
    m_sNumRows = Toshi::TMath::Min(64, Toshi::TMath::Max(1, value.GetInteger()));
}

Toshi::TClass PGUIGridLayout::m_sClass("PGUIGridLayout", &PGUILayoutManager::m_sClass, PGUIGridLayout::CreateObject, PGUIGridLayout::CreateObjectInPlace,
                                       PGUIGridLayout::InitialiseStatic, PGUIGridLayout::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIGridLayout::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIGridLayout;
}

Toshi::TObject* __stdcall PGUIGridLayout::CreateObject()
{
    return new PGUIGridLayout;
}

Toshi::TClass& PGUIGridLayout::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUIGridLayout::InitialiseStatic()
{
    int sortHint = 0;
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::PGUILayoutManager::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    Toshi::TGUIPropertySpec* spec;
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("columns"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIGridLayout::Set_columns_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIGridLayout::Get_columns_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("rows"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIGridLayout::Set_rows_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIGridLayout::Get_rows_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    Toshi::TGUIInterface::AddLayoutClass(new Toshi::TGUILayoutInfo(Toshi::TSystem::GetCStringPool()->Get("PGUIGridLayout"), Toshi::TSystem::GetCStringPool()->Get("Grid Layout"), ms_oPropertySet));
}

// Frees the layout info and the property specs that InitialiseStatic made
void __stdcall PGUIGridLayout::DeinitialiseStatic()
{
    delete ms_layout_info;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}
