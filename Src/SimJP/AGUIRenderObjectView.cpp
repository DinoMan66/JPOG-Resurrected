// AGUIRenderObject: the viewport and the copy; called out of line by AGUIRenderObjectScene.cpp.
#include "AGUIRenderClasses.h"
#include "AGUISystem.h"
#include "TGUIRectangle.h"
#include "TViewport.h"

void AGUIRenderObject::SetViewRectangle(const Toshi::TGUIRectangle& rectangle)
{
    PGUITRDisplayContext* context = AGUISystem::GetGUISystem()->GetDisplayContext();
    m_pViewport->SetX(rectangle.GetX() * context->GetScaleX());
    m_pViewport->SetY(rectangle.GetY() * context->GetScaleY());
    m_pViewport->SetWidth(rectangle.GetWidth() * context->GetScaleX());
    m_pViewport->SetHeight(rectangle.GetHeight() * context->GetScaleY());
}

AAnimatableObject* AGUIRenderObject::InsertAnimatable(const char* name, const Toshi::TVector3& position, const Toshi::TQuaternion& facing, const char* animation, const Toshi::TCString* skin)
{
    return InsertAnimatable(0, name, position, facing, animation, skin);
}

AGUIRenderObject* AGUIRenderObject::Clone() const
{
    return new AGUIRenderObject(*this);
}
