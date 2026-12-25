// TCameraViewportHandler: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TCameraObject.h"
#include "TTransformObject.h"
#include "TViewport.h"
#include "TScene.h"
#include "TRenderInterface.h"
#include "TRenderContext.h"
#include "TMath.h"
#include <math.h>

namespace Toshi {

TRenderInterface* TCameraViewportHandler::GetRenderer()                 // 0xeb30
{
    if (GetCamera().GetViewport())
        return GetCamera().GetViewport()->GetRenderer();
    return 0;
}

bool __stdcall TCameraViewportHandler::OnBeginRenderEvent(TCameraViewportHandler* handler, TViewport* viewport,
                                                          TViewport::BeginRenderEvent* event) // 0xeb60
{
    TCameraObject& camera = *handler->m_pCamera;
    TRenderContext* context = viewport->GetRenderContext();
    if (!camera.m_bEnabled)
        return true;

    TRenderContext::PROJECTIONPARAMS params = context->GetProjectionParameters();
    params.m_Centre.x = camera.GetProjectionCentreX() * context->GetViewportParameters().fWidth;
    params.m_Centre.y = camera.GetProjectionCentreY() * context->GetViewportParameters().fHeight;
    if (camera.GetFOVMode() == TCameraObject::FOVMODE_HORIZONTAL)
    {
        params.m_Proj.y = params.m_Proj.x =
            context->GetViewportParameters().fWidth * 0.5f / tan(camera.GetFOV() * 0.5f);
        if (camera.m_eProjType == TCameraObject::PROJTYPE_PERSPECTIVE)
            params.m_Proj.y *= TRenderInterface::GetRenderer()->GetPixelAspectRatio();
    }
    else
    {
        params.m_Proj.x = params.m_Proj.y =
            context->GetViewportParameters().fHeight * 0.5f / tan(camera.GetFOV() * 0.5f);
        if (camera.m_eProjType == TCameraObject::PROJTYPE_PERSPECTIVE)
            params.m_Proj.x /= TRenderInterface::GetRenderer()->GetPixelAspectRatio();
    }
    params.m_fNearClip = camera.GetNear();
    params.m_fFarClip = camera.GetFar();
    context->SetProjectionParameters(params);

    switch (camera.m_eProjType)
    {
    case TCameraObject::PROJTYPE_PERSPECTIVE:
        context->SetProjType(TRenderContext::PROJTYPE_PERSPECTIVE);
        break;
    case TCameraObject::PROJTYPE_ORTHOGRAPHIC:
        context->SetProjType(TRenderContext::PROJTYPE_ORTHOGRAPHIC);
        break;
    }

    TMatrix44 matrix;
    camera.GetTransformObject()->GetLocalMatrix(matrix);
    matrix.InvertOrthogonal();
    context->SetWorldViewMatrix(matrix);
    context->SetModelViewMatrix(matrix);
    context->Update();
    return true;
}

} // namespace Toshi
