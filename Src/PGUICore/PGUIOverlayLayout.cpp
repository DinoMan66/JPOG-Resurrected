// PGUIOverlayLayout accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUIOverlayLayout.h"
#include "TGUIWidget.h"
#include "TMath.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUILayoutInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"

Toshi::TGUILayoutInfo* PGUIOverlayLayout::ms_layout_info;

PGUIOverlayLayout::PGUIOverlayLayout(const PGUIOverlayLayout& other)
    : TGUILayoutManager(other)
{
    m_bForceSameWidth = other.m_bForceSameWidth;
    m_bForceSameHeight = other.m_bForceSameHeight;
    m_bFillHorizontal = other.m_bFillHorizontal;
    m_bFillVertical = other.m_bFillVertical;
    m_eJustifyHoriz = other.m_eJustifyHoriz;
    m_eJustifyVert = other.m_eJustifyVert;
    m_pLayoutInfo = ms_layout_info;
}

PGUIOverlayLayout::~PGUIOverlayLayout()
{
}

PGUIOverlayLayout* PGUIOverlayLayout::Clone() const
{
    return new (tmalloc(sizeof(PGUIOverlayLayout), 0, -1)) PGUIOverlayLayout(*this);
}

PGUIOverlayLayout::Alignment PGUIOverlayLayout::GetJustifyVert() const
{
    return m_eJustifyVert;
}

PGUIOverlayLayout::Alignment PGUIOverlayLayout::GetJustifyHoriz() const
{
    return m_eJustifyHoriz;
}

bool PGUIOverlayLayout::GetForceSameHeight() const
{
    return m_bForceSameHeight;
}

bool PGUIOverlayLayout::GetForceSameWidth() const
{
    return m_bForceSameWidth;
}

void PGUIOverlayLayout::SetJustifyHoriz(Alignment alignment)
{
    m_eJustifyHoriz = alignment;
}

void PGUIOverlayLayout::SetJustifyVert(Alignment alignment)
{
    m_eJustifyVert = alignment;
}

void PGUIOverlayLayout::SetForceSameHeight(bool force)
{
    m_bForceSameHeight = force;
}

void PGUIOverlayLayout::SetForceSameWidth(bool force)
{
    m_bForceSameWidth = force;
}

PPropertyValue PGUIOverlayLayout::Get_justifyvert_property() const
{
    return PPropertyValue((int)m_eJustifyVert);
}

void PGUIOverlayLayout::Set_justifyvert_property(const PPropertyValue& value)
{
    m_eJustifyVert = (Alignment)value.GetInteger();
}

PPropertyValue PGUIOverlayLayout::Get_justifyhoriz_property() const
{
    return PPropertyValue((int)m_eJustifyHoriz);
}

void PGUIOverlayLayout::Set_justifyhoriz_property(const PPropertyValue& value)
{
    m_eJustifyHoriz = (Alignment)value.GetInteger();
}

bool PGUIOverlayLayout::Val_fillvertical_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_BOOL);
}

PPropertyValue PGUIOverlayLayout::Get_fillvertical_property() const
{
    return PPropertyValue(m_bFillVertical);
}

void PGUIOverlayLayout::Set_fillvertical_property(const PPropertyValue& value)
{
    m_bFillVertical = value.GetBoolean();
}

bool PGUIOverlayLayout::Val_fillhorizontal_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_BOOL);
}

PPropertyValue PGUIOverlayLayout::Get_fillhorizontal_property() const
{
    return PPropertyValue(m_bFillHorizontal);
}

void PGUIOverlayLayout::Set_fillhorizontal_property(const PPropertyValue& value)
{
    m_bFillHorizontal = value.GetBoolean();
}

bool PGUIOverlayLayout::Val_sameheight_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_BOOL);
}

PPropertyValue PGUIOverlayLayout::Get_sameheight_property() const
{
    return PPropertyValue(m_bForceSameHeight);
}

void PGUIOverlayLayout::Set_sameheight_property(const PPropertyValue& value)
{
    m_bForceSameHeight = value.GetBoolean();
}

bool PGUIOverlayLayout::Val_samewidth_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_BOOL);
}

PPropertyValue PGUIOverlayLayout::Get_samewidth_property() const
{
    return PPropertyValue(m_bForceSameWidth);
}

void PGUIOverlayLayout::Set_samewidth_property(const PPropertyValue& value)
{
    m_bForceSameWidth = value.GetBoolean();
}

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIOverlayLayout::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIOverlayLayout::ms_oPropertySet;

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIOverlayLayout::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIOverlayLayout::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUIOverlayLayout::Serialise(PProperties* properties)
{
    if (!TGUILayoutManager::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIOverlayLayout::Deserialise(const PProperties* properties)
{
    if (!TGUILayoutManager::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIOverlayLayout::Val_justifyhoriz_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (value.GetInteger() == 0 || value.GetInteger() == 1
        || value.GetInteger() == 2);
}

bool PGUIOverlayLayout::Val_justifyvert_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (value.GetInteger() == 0 || value.GetInteger() == 1
        || value.GetInteger() == 2);
}

Toshi::TClass PGUIOverlayLayout::m_sClass("PGUIOverlayLayout", &Toshi::TGUILayoutManager::m_sClass, PGUIOverlayLayout::CreateObject, PGUIOverlayLayout::CreateObjectInPlace,
                                          PGUIOverlayLayout::InitialiseStatic, PGUIOverlayLayout::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIOverlayLayout::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIOverlayLayout;
}

Toshi::TObject* __stdcall PGUIOverlayLayout::CreateObject()
{
    return new PGUIOverlayLayout;
}

Toshi::TClass& PGUIOverlayLayout::GetClass() const
{
    return m_sClass;
}

// The names of the property values
static const char* const s_apszJustifyHorizNames[] = { "left", "center", "right" };
static const char* const s_apszJustifyVertNames[] = { "top", "center", "bottom" };

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUIOverlayLayout::InitialiseStatic()
{
    int sortHint = 0;
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUILayoutManager::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    Toshi::TGUIPropertySpec* spec;
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("samewidth"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIOverlayLayout::Set_samewidth_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIOverlayLayout::Get_samewidth_property),
        PPropertyValue::TYPE_BOOL, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("sameheight"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIOverlayLayout::Set_sameheight_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIOverlayLayout::Get_sameheight_property),
        PPropertyValue::TYPE_BOOL, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("fillhorizontal"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIOverlayLayout::Set_fillhorizontal_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIOverlayLayout::Get_fillhorizontal_property),
        PPropertyValue::TYPE_BOOL, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("fillvertical"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIOverlayLayout::Set_fillvertical_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIOverlayLayout::Get_fillvertical_property),
        PPropertyValue::TYPE_BOOL, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("justifyhoriz"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIOverlayLayout::Set_justifyhoriz_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIOverlayLayout::Get_justifyhoriz_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 3, s_apszJustifyHorizNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("justifyvert"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIOverlayLayout::Set_justifyvert_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIOverlayLayout::Get_justifyvert_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 3, s_apszJustifyVertNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    Toshi::TGUIInterface::AddLayoutClass(new Toshi::TGUILayoutInfo(Toshi::TSystem::GetCStringPool()->Get("PGUIOverlayLayout"), Toshi::TSystem::GetCStringPool()->Get("Overlay Layout"), ms_oPropertySet));
}

// Frees the layout info and the property specs that InitialiseStatic made
void __stdcall PGUIOverlayLayout::DeinitialiseStatic()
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

// The children lie on top of each other, so the widget is as large as the largest of them
void PGUIOverlayLayout::DoLayout(Toshi::TGUIWidget* widget, int& width, int& height) const
{
    if (widget->GetChildCount() == 0) {
        width = 0;
        height = 0;
        return;
    }
    int marginLeft;
    int marginRight;
    int marginTop;
    int marginBottom;
    widget->GetMargins(marginLeft, marginRight, marginTop, marginBottom);
    int totalWidth = 0;
    int totalHeight = 0;
    int maxWidth = 0;
    int maxHeight = 0;
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator child(widget->GetChildren().Begin());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator childEnd(widget->GetChildren().End());
    for (; child != childEnd; ++child) {
        if (child->GetPlaceMode() != Toshi::TGUIWidget::PLACE_MODE_0) {
            int childWidth = child->GetWidth();
            int childHeight = child->GetHeight();
            if (childWidth >= 0 && childHeight >= 0) {
                maxWidth = Toshi::TMath::Max(childWidth, maxWidth);
                maxHeight = Toshi::TMath::Max(childHeight, maxHeight);
                totalHeight = Toshi::TMath::Max(totalHeight, childHeight);
                totalWidth = Toshi::TMath::Max(totalWidth, childWidth);
            }
        }
    }
    if (m_bForceSameWidth) {
        totalWidth = maxWidth;
    }
    if (m_bForceSameHeight) {
        totalHeight = maxHeight;
    }
    width = totalWidth + marginLeft + marginRight;
    height = totalHeight + marginTop + marginBottom;
}
