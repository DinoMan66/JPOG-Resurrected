// AScopeCamera: aiming and riding on a unit.
#include "AScopeCamera.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "TMath.h"

extern AApplication g_oTheApp;

void AScopeCamera::SnapFacingToAimCursor()
{
    Toshi::TVector3 origin;
    Toshi::TVector3 direction;
    GetBaseTargetRay(origin, direction);
    SetFacing(direction);
}

void AScopeCamera::SetAimToPos(const Toshi::TVector3& position)
{
    Toshi::TVector2 screenPosition;
    g_oTheApp.GetRootTask()->GetARenderer()->ConvertToScreenCoords(this, position, screenPosition);
    ACamera::ConvertRenderScreenToGuiScreen(screenPosition, m_oAimCursor);
}

void AScopeCamera::AttachToUnit(AUnit* unit, const Toshi::TCString& locatorName, bool keepAttached, bool resetAim)
{
    ALocator* locator = static_cast<AVisibleUnit*>(unit)->GetAnimatableObject()->GetLocatorSet()->GetLocator(locatorName);
    int locatorIndex = !locator ? -1 : locator->GetID();
    AttachToUnit(unit, locatorIndex, keepAttached, resetAim);
}

void AScopeCamera::AttachToUnit(AUnit* unit, int locator, bool keepAttached, bool resetAim)
{
    m_unk418 = unit->m_oProxy;
    m_unk41C = locator;
    UpdateAttachPosition();
    if (resetAim)
    {
        m_fAimYaw = 0.0f;
        m_fAimPitch = 0.0f;
    }
    if (!keepAttached)
    {
        StopAttachToUnit();
    }
    UpdateFacing();
    UpdatePosition();
}

void AScopeCamera::GetTargetRay(Toshi::TVector3& origin, Toshi::TVector3& direction) const
{
    ARenderer* renderer = g_oTheApp.GetRootTask()->GetARenderer();
    Toshi::TVector2 screenPosition;
    ACamera::ConvertGuiScreenToRenderScreen(m_oAimCursor, screenPosition);
    renderer->ConvertScreenCoordsToWorldCoords(this, screenPosition, origin, direction);
}

void AScopeCamera::SetCameraFlags()
{
    SetFlag(static_cast<FLAGS>(6), false);
    SetFlag(static_cast<FLAGS>(0xC), false);
    SetFlag(static_cast<FLAGS>(0xE), false);
    SetFlag(static_cast<FLAGS>(8), false);
    SetFlag(static_cast<FLAGS>(7), false);
    SetFlag(static_cast<FLAGS>(0x12), true);
    SetFlag(static_cast<FLAGS>(0), false);
    SetFlag(static_cast<FLAGS>(1), false);
    SetFlag(static_cast<FLAGS>(0x15), false);
}

void AScopeCamera::UpdateAttachPosition()
{
    AVisibleUnit* unit = static_cast<AVisibleUnit*>(m_unk418->GetUnit());
    if (unit)
    {
        ALocator* locator = unit->GetAnimatableObject()->GetLocatorSet()->GetLocator(m_unk41C);
        if (locator)
        {
            locator->GetTranslate(m_oBasePosition);
            locator->GetForwardX(m_oBaseFacing);
        }
        else
        {
            m_oBasePosition = unit->GetSteer().GetPosition();
            m_oBaseFacing = unit->GetSteer().GetFacingDir();
        }
    }
    else
    {
        m_unk418 = 0;
    }
}

void AScopeCamera::Recoil(float strength, float duration)
{
    m_unk420 = strength;
    m_unk424 = Toshi::TMath::Max(duration, Toshi::TMath::FLOATEPSILON);
    m_unk428 = duration;
}

void AScopeCamera::StopAttachToUnit()
{
    m_unk41C = -1;
    m_unk418 = 0;
}
