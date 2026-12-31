// PGUIHorizontalSplit accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUIHorizontalSplit.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"
#include "TGUIStyle.h"
#include "TMath.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIHorizontalSplit::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIHorizontalSplit::ms_oPropertySet;

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIHorizontalSplit::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIHorizontalSplit::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

Toshi::TGUIWidgetInfo* PGUIHorizontalSplit::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIHorizontalSplit::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

inline Toshi::TGUIWidget* PGUIHorizontalSplit::GetTopWidget() const   // inline: Pack reads it in place; still exported
{
    if (GetChildCount() > 0)
    {
        return GetChildren().Head();
    }

    return 0;
}

inline Toshi::TGUIWidget* PGUIHorizontalSplit::GetBottomWidget() const
{
    if (GetChildCount() >= 2)
    {
        return GetChildren().Head()->Next();
    }

    return 0;
}

bool PGUIHorizontalSplit::Deserialise(const PProperties* properties)
{
    if (!PGUIPanel::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIHorizontalSplit::Serialise(PProperties* properties)
{
    if (!PGUIPanel::Serialise(properties)) {
        return false;
    }
    return true;
}

PGUIHorizontalSplit* PGUIHorizontalSplit::Clone() const
{
    return new PGUIHorizontalSplit(*this);
}

PPropertyValue PGUIHorizontalSplit::Get_stretchbottom_property() const
{
    return PPropertyValue(m_fStretchBottom);
}

void PGUIHorizontalSplit::Set_stretchbottom_property(const PPropertyValue& value)
{
    m_fStretchBottom = value.GetFloat();
}

PPropertyValue PGUIHorizontalSplit::Get_stretchtop_property() const
{
    return PPropertyValue(m_fStretchTop);
}

void PGUIHorizontalSplit::Set_stretchtop_property(const PPropertyValue& value)
{
    m_fStretchTop = value.GetFloat();
}

PGUIHorizontalSplit::PGUIHorizontalSplit(const PGUIHorizontalSplit& other)
    : PGUIPanel(other)
{
    m_fStretchTop = other.m_fStretchTop;
    m_fStretchBottom = other.m_fStretchBottom;
}

bool PGUIHorizontalSplit::Val_stretchtop_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT) && value.GetFloat() >= 0.0f;
}

Toshi::TClass PGUIHorizontalSplit::m_sClass("PGUIHorizontalSplit", &PGUIPanel::m_sClass, PGUIHorizontalSplit::CreateObject, PGUIHorizontalSplit::CreateObjectInPlace,
                                            PGUIHorizontalSplit::InitialiseStatic, PGUIHorizontalSplit::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIHorizontalSplit::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIHorizontalSplit;
}

Toshi::TObject* __stdcall PGUIHorizontalSplit::CreateObject()
{
    return new PGUIHorizontalSplit;
}

Toshi::TClass& PGUIHorizontalSplit::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUIHorizontalSplit::InitialiseStatic()
{
    int sortHint = 0;
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIPanel::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    Toshi::TGUIPropertySpec* spec;
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("stretchtop"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIHorizontalSplit::Set_stretchtop_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIHorizontalSplit::Get_stretchtop_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("stretchbottom"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIHorizontalSplit::Set_stretchbottom_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIHorizontalSplit::Get_stretchbottom_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("splitter"));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIHorizontalSplit"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Horizontal Splitter"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIPanel::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIHorizontalSplit::DeinitialiseStatic()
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

// The space that the two widgets leave free goes to them in the ratio of their stretch factors.
void PGUIHorizontalSplit::Pack()
{
    Toshi::TGUIWidget* top = GetTopWidget();
    Toshi::TGUIWidget* bottom = GetBottomWidget();
    int topHeight = 64;
    int bottomHeight = 64;
    if (top != 0) {
        topHeight = top->GetHeight();
    }
    if (bottom != 0) {
        bottomHeight = bottom->GetHeight();
    }
    int splitterWidth = 0;
    int splitterHeight = 0;
    if (GetStyle() != 0) {
        GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), splitterWidth, splitterHeight);
    }
    int space = GetHeight() - (splitterHeight + topHeight + bottomHeight);
    float stretch = m_fStretchTop + m_fStretchBottom;
    if (stretch == 0.0f) {
        topHeight += space / 2;
    } else {
        topHeight = (int)Toshi::TMath::Floor(topHeight + space * (m_fStretchTop / stretch));
    }
    bottomHeight = GetHeight() - splitterHeight - topHeight;
    if (top != 0) {
        top->SetSize(GetWidth(), topHeight);
        top->SetPosition(0, 0);
    }
    if (bottom != 0) {
        bottom->SetSize(GetWidth(), bottomHeight);
        bottom->SetPosition(0, topHeight + splitterHeight);
    }
    if (GetStyle() != 0) {
        SetComponentBBox(0, 0, 0, GetWidth(), GetHeight());
        SetComponentBBox(1, 0, topHeight, GetWidth(), splitterHeight);
    }
    if (top != 0) {
        top->Pack();
    }
    if (bottom != 0) {
        bottom->Pack();
    }
}
