// APositionArrow: the arrow that marks a position on the ground.
#include "APositionArrow.h"
#include "TJPShadowFudgeNode.h"
#include "TLightingNode.h"
#include "TTransformObject.h"
#include "TGFXFileInstanceObject.h"
#include "AInstanceNode.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AAnimatableObject.h"
#include "TVector.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APositionArrow)

const Toshi::TVector2& APositionArrow::GetPosition()
{
    return m_oPosition;
}

void APositionArrow::SetVisible(const bool& visible)
{
    m_pAnimObject->SetVisible(visible);
    m_pAnimObject->SetRender(visible, false);
}

void APositionArrow::SetPosition(const Toshi::TVector3& position)
{
    Toshi::TVector2 position2D;
    position2D.SetXZFromVector3(position);
    m_oPosition = position2D;
}

void APositionArrow::Render()
{
    m_pAnimObject->SetScaleDirect(3.5f);
}

bool APositionArrow::IsVisible()
{
    return m_pAnimObject->IsVisible();
}

void APositionArrow::SetSceneGraphGroup(const AGameController::SCENEGRAPHMODELGROUPS& group)
{
    AGameController* gameController = g_oTheApp.GetRootTask()->GetGameController();
    Toshi::TLightingNode* node = gameController->GetSceneGraphGroup(group);
    m_pAnimObject->GetModelInstance()->m_pInstanceNode->GetInstance()->GetTransformObject()->SetParent(node);
}

void APositionArrow::SetPosition(const Toshi::TVector2& position)
{
    m_oPosition = position;
}
