// AGUIRenderObject: a widget that renders a 3D scene.
#include "AGUIRenderObject.h"
#include "TGUIPropertySpec.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TGUIInterface.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_CREATE_CONCRETE(AGUIRenderObject)

// Copies the properties of the base widget and registers the widget class with the GUI
void __stdcall AGUIRenderObject::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it)
    {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("AGUIRenderObject"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("GUI Render Object"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

void __stdcall AGUIRenderObject::DeinitialiseStatic()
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






void AGUIRenderObject::SetViewportVisible(bool visible)
{
    m_bViewportVisible = visible;
}


const Toshi::TArray<Toshi::TGUIPropertySpec*>* AGUIRenderObject::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* AGUIRenderObject::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void AGUIRenderObject::Pack()
{
    SetValidated(true);
}

void AGUIRenderObject::Layout(short width, short height)
{
    SetLayoutValid(true);
}
