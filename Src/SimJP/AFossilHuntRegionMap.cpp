// AFossilHuntRegionMap: the map of fossil hunting regions.
#include "AFossilHuntRegionMap.h"
#include "TGUIPropertySpec.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TGUIInterface.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_CREATE_CONCRETE(AFossilHuntRegionMap)

// Copies the properties of the base widget and registers the widget class with the GUI
void __stdcall AFossilHuntRegionMap::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it)
    {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("AFossilHuntRegionMap"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("(Abstract) Fossil Hunt Region Map"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(false);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

void __stdcall AFossilHuntRegionMap::DeinitialiseStatic()
{
    delete ms_widget_info;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it)
    {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

int AFossilHuntRegionMap::GetYOffset() const
{
    return 0;
}

int AFossilHuntRegionMap::GetXOffset() const
{
    return 0;
}

bool AFossilHuntRegionMap::AcceptsFocus() const
{
    return true;
}

void AFossilHuntRegionMap::SetFixedSelectedRegion(bool fixedRegion)
{
    m_bFixedSelectedRegion = fixedRegion;
}

void AFossilHuntRegionMap::Pack()
{
    SetValidated(true);
}

const Toshi::TGUIWidgetInfo* __stdcall AFossilHuntRegionMap::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* AFossilHuntRegionMap::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* AFossilHuntRegionMap::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool AFossilHuntRegionMap::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties))
    {
        return false;
    }
    return true;
}

bool AFossilHuntRegionMap::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties))
    {
        return false;
    }
    return true;
}
