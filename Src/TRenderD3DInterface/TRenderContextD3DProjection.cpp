// TRenderContextD3D: the projection matrices (Update calls them out of line, MATCHING_NOTES TU-split rule).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TRenderContextD3D.h"

namespace Toshi {

// Maps the viewport to -1..1 (y pointing up) and the depth range to 0..1
void TRenderContextD3D::ComputePerspectiveProjection()
{
    m_oViewProjectionMatrix.m_f11 = m_oProjParams.m_Proj.x * 2.0f / m_oViewportParams.fWidth;
    m_oViewProjectionMatrix.m_f21 = 0.0f;
    m_oViewProjectionMatrix.m_f31 = m_oProjParams.m_Centre.x * 2.0f / m_oViewportParams.fWidth - 1.0f;
    m_oViewProjectionMatrix.m_f41 = 0.0f;
    m_oViewProjectionMatrix.m_f12 = 0.0f;
    m_oViewProjectionMatrix.m_f22 = -(m_oProjParams.m_Proj.y * 2.0f / m_oViewportParams.fHeight);
    m_oViewProjectionMatrix.m_f32 = 1.0f - m_oProjParams.m_Centre.y * 2.0f / m_oViewportParams.fHeight;
    m_oViewProjectionMatrix.m_f42 = 0.0f;
    m_oViewProjectionMatrix.m_f13 = 0.0f;
    m_oViewProjectionMatrix.m_f23 = 0.0f;
    m_oViewProjectionMatrix.m_f33 = m_oProjParams.m_fFarClip / (m_oProjParams.m_fFarClip - m_oProjParams.m_fNearClip);
    m_oViewProjectionMatrix.m_f43 = -(m_oProjParams.m_fNearClip * m_oProjParams.m_fFarClip) / (m_oProjParams.m_fFarClip - m_oProjParams.m_fNearClip);
    m_oViewProjectionMatrix.m_f14 = 0.0f;
    m_oViewProjectionMatrix.m_f24 = 0.0f;
    m_oViewProjectionMatrix.m_f34 = 1.0f;
    m_oViewProjectionMatrix.m_f44 = 0.0f;
}

void TRenderContextD3D::ComputeOrthographicProjection()
{
    m_oViewProjectionMatrix.m_f11 = m_oProjParams.m_Proj.x * 2.0f / m_oViewportParams.fWidth;
    m_oViewProjectionMatrix.m_f21 = 0.0f;
    m_oViewProjectionMatrix.m_f31 = 0.0f;
    m_oViewProjectionMatrix.m_f41 = m_oProjParams.m_Centre.x * 2.0f / m_oViewportParams.fWidth - 1.0f;
    m_oViewProjectionMatrix.m_f12 = 0.0f;
    m_oViewProjectionMatrix.m_f22 = -(m_oProjParams.m_Proj.y * 2.0f / m_oViewportParams.fHeight);
    m_oViewProjectionMatrix.m_f32 = 0.0f;
    m_oViewProjectionMatrix.m_f42 = 1.0f - m_oProjParams.m_Centre.y * 2.0f / m_oViewportParams.fHeight;
    m_oViewProjectionMatrix.m_f13 = 0.0f;
    m_oViewProjectionMatrix.m_f23 = 0.0f;
    m_oViewProjectionMatrix.m_f33 = 1.0f / (m_oProjParams.m_fFarClip - m_oProjParams.m_fNearClip);
    m_oViewProjectionMatrix.m_f43 = -m_oProjParams.m_fNearClip / (m_oProjParams.m_fFarClip - m_oProjParams.m_fNearClip);
    m_oViewProjectionMatrix.m_f14 = 0.0f;
    m_oViewProjectionMatrix.m_f24 = 0.0f;
    m_oViewProjectionMatrix.m_f34 = 0.0f;
    m_oViewProjectionMatrix.m_f44 = 1.0f;
}

// The side planes go through the eye: each is the cross product of two corners of the image at distance 1
void TRenderContextD3D::ComputePerspectiveFrustum()
{
    float scaleX = 1.0f / m_oProjParams.m_Proj.x;
    float scaleY = 1.0f / m_oProjParams.m_Proj.y;
    float left = -m_oProjParams.m_Centre.x * scaleX;
    float right = (m_oViewportParams.fWidth - m_oProjParams.m_Centre.x) * scaleX;
    float top = -m_oProjParams.m_Centre.y * scaleY;
    float bottom = (m_oViewportParams.fHeight - m_oProjParams.m_Centre.y) * scaleY;

    TVector4 topLeft(left, top, 1.0f, 0.0f);
    TVector4 topRight(right, top, 1.0f, 0.0f);
    TVector4 bottomLeft(left, bottom, 1.0f, 0.0f);
    TVector4 bottomRight(right, bottom, 1.0f, 0.0f);

    m_aViewPlanes[0].AsVector4().CrossProduct(topLeft, bottomLeft);
    m_aViewPlanes[1].AsVector4().CrossProduct(bottomRight, topRight);
    m_aViewPlanes[2].AsVector4().CrossProduct(topRight, topLeft);
    m_aViewPlanes[3].AsVector4().CrossProduct(bottomLeft, bottomRight);
    m_aViewPlanes[0].AsNormal().Normalise();
    m_aViewPlanes[1].AsNormal().Normalise();
    m_aViewPlanes[2].AsNormal().Normalise();
    m_aViewPlanes[3].AsNormal().Normalise();
    m_aViewPlanes[4].Set(0.0f, 0.0f, -1.0f, -m_oProjParams.m_fNearClip);
    m_aViewPlanes[5].Set(0.0f, 0.0f, 1.0f, m_oProjParams.m_fFarClip);

    m_aGuardPlanes[0] = m_aViewPlanes[0];
    m_aGuardPlanes[1] = m_aViewPlanes[1];
    m_aGuardPlanes[2] = m_aViewPlanes[2];
    m_aGuardPlanes[3] = m_aViewPlanes[3];
    m_aGuardPlanes[4] = m_aViewPlanes[4];
    m_aGuardPlanes[5] = m_aViewPlanes[5];
}

void TRenderContextD3D::ComputeOrthographicFrustum()
{
    float scaleX = 1.0f / m_oProjParams.m_Proj.x;
    float scaleY = 1.0f / m_oProjParams.m_Proj.y;
    float left = -m_oProjParams.m_Centre.x * scaleX;
    float right = (m_oViewportParams.fWidth - m_oProjParams.m_Centre.x) * scaleX;
    float top = -m_oProjParams.m_Centre.y * scaleY;
    float bottom = (m_oViewportParams.fHeight - m_oProjParams.m_Centre.y) * scaleY;

    m_aViewPlanes[0].Set(-1.0f, 0.0f, 0.0f, -left);
    m_aViewPlanes[1].Set(1.0f, 0.0f, 0.0f, right);
    m_aViewPlanes[2].Set(0.0f, -1.0f, 0.0f, -top);
    m_aViewPlanes[3].Set(0.0f, 1.0f, 0.0f, bottom);
    m_aViewPlanes[4].Set(0.0f, 0.0f, -1.0f, -m_oProjParams.m_fNearClip);
    m_aViewPlanes[5].Set(0.0f, 0.0f, 1.0f, m_oProjParams.m_fFarClip);

    m_aGuardPlanes[0] = m_aViewPlanes[0];
    m_aGuardPlanes[1] = m_aViewPlanes[1];
    m_aGuardPlanes[2] = m_aViewPlanes[2];
    m_aGuardPlanes[3] = m_aViewPlanes[3];
    m_aGuardPlanes[4] = m_aViewPlanes[4];
    m_aGuardPlanes[5] = m_aViewPlanes[5];
}

} // namespace Toshi
