// AGUIRenderModel: the camera settings and the copy; called out of line by the rest of the class.
#include "AGUIRenderClasses.h"
#include "TCameraObject.h"

// The transform is fetched and not used.
void AGUIRenderModel::UpdateCameraSettings()
{
    m_pCamera->GetTransformObject();
}

AGUIRenderModel* AGUIRenderModel::Clone() const
{
    return new AGUIRenderModel(*this);
}

Toshi::TObject* __stdcall AGUIRenderModel::CreateObject()
{
    return new AGUIRenderModel(true, true);
}

Toshi::TObject* __stdcall AGUIRenderModel::CreateObjectInPlace(void* memory)
{
    return new (memory) AGUIRenderModel(true, true);
}
