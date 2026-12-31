// AGUIRenderObject: the copy constructor (Clone calls it out of line). The scene, camera and lights are not copied.
#include "AGUIRenderObject.h"

AGUIRenderObject::AGUIRenderObject(const AGUIRenderObject& other)
    : Toshi::TGUIWidget(other), m_apLights(10), m_oAnimatables(10)
{
    m_pWidgetInfo = ms_widget_info;
}
