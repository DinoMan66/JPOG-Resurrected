// AFossilHuntWorldMap: the property sets and the widget information of the class.
#include "TNewDelete.h"
#include "AFossilHuntWorldMap.h"
#include "TGUIInterface.h"
#include "TGUIPropertySpec.h"
#include "TGUIStateVarInfo.h"
#include "TGUIWidgetInfo.h"
#include "TSystem.h"

// Copies the properties of the base widget and registers the widget class with the GUI
void __stdcall AFossilHuntWorldMap::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = AFossilHuntRegionMap::ms_oPropertySet->Begin(); it.IsValid(); ++it)
    {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("AFossilHuntWorldMap"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Fossil Hunt World Map"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(AFossilHuntRegionMap::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

void __stdcall AFossilHuntWorldMap::DeinitialiseStatic()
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
