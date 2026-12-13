// AGUIRenderModel (SimJP.exe)
#include "ARegisteredClasses.h"

void AGUIRenderModel::SetViewAngle(float angle)
{
    m_fViewAngle = angle;
    UpdateCameraSettings();
}

void AGUIRenderModel::SetViewRadius(float radius)
{
    m_fViewRadius = radius;
    UpdateCameraSettings();
}

void AGUIRenderModel::SetModelOffset(const Toshi::TVector3& offset)
{
    m_oModelOffset = offset;
    UpdateCameraSettings();
}
