// AGUIRenderObject: a widget that renders a 3D scene.
#include "AGUIRenderObject.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AGUIRenderObject)

bool AGUIRenderObject::IsViewportVisible() const
{
    return m_bViewportVisible;
}

Toshi::TLightingNode* AGUIRenderObject::GetLight(int index)
{
    return m_ppLights[index];
}

Toshi::TCameraObject& AGUIRenderObject::GetCamera()
{
    return *m_pCamera;
}

Toshi::TViewport* AGUIRenderObject::GetViewport()
{
    return m_pViewport;
}

Toshi::TScene* AGUIRenderObject::GetScene()
{
    return m_pScene;
}

void AGUIRenderObject::SetViewportVisible(bool visible)
{
    m_bViewportVisible = visible;
}

const Toshi::TGUIWidgetInfo* __stdcall AGUIRenderObject::GetStaticWidgetInfo()
{
    return ms_widget_info;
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
    m_bPacked = true;
}
