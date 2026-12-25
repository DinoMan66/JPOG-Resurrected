// AFossilHuntGroundMap: the map the player picks a fossil hunting ground on.
#include "AFossilHuntGroundMap.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "AFossilHuntDigSite.h"
#include "AFossilHuntManager.h"
#include "TGUIPropertySpec.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TGUIInterface.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_CREATE_CONCRETE(AFossilHuntGroundMap)

// Copies the properties of the base widget and registers the widget class with the GUI
void __stdcall AFossilHuntGroundMap::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = AFossilHuntRegionMap::ms_oPropertySet->Begin(); it.IsValid(); ++it)
    {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("AFossilHuntGroundMap"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Fossil Hunt Ground  Map"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(AFossilHuntRegionMap::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

void __stdcall AFossilHuntGroundMap::DeinitialiseStatic()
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

int AFossilHuntGroundMap::GetYOffset() const
{
    return 0;
}

int AFossilHuntGroundMap::GetXOffset() const
{
    return 0x100;
}

const Toshi::TGUIWidgetInfo* __stdcall AFossilHuntGroundMap::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* AFossilHuntGroundMap::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* AFossilHuntGroundMap::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

// Teams can be added while the site and the manager have room, and removed while there are some
void AFossilHuntGroundMap::UpdateWidgetActions()
{
    AFossilHuntManager* manager = AParkManager::GetFossilHuntManager();
    AFossilHuntDigSite* digSite = static_cast<AFossilHuntDigSite*>(m_pSelectedRegion);
    bool canRemove = digSite && digSite->GetAllocatedTeams() > 0;
    bool canAdd = digSite && digSite->GetAllocatedTeams() < digSite->GetMaxTeams() && manager->GetAllocatedTeams() < manager->GetMaxTeams();
    m_pRemoveTeamAction->SetEnabled(canRemove);
    m_pAddTeamAction->SetEnabled(canAdd);
    AGUISystem::GetGUISystem()->UpdateContextButtonLabels();
}
