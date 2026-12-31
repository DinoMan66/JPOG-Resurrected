// AArtifactPlacementState: the state of placing an artifact.
#include "AArtifactPlacementState.h"
#include "TNewDelete.h"
#include "ADeployArtifactServiceTarget.h"
#include "AParkManager.h"
#include "AActualStaffControllerList.h"
#include "ASimJPTerrain.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AArtifactPlacementState)

void AArtifactPlacementState::DeployArtifact_DinoFunBall(const Toshi::TVector2& position)
{
}

void AArtifactPlacementState::DeployArtifact_DinoChewToy(const Toshi::TVector2& position)
{
}

AArtifactPlacementState::AArtifactPlacementState(int type)
{
    m_unk60 = type;
    m_pPositionDecal = 0;
    m_ucFlags = 0;
}

AArtifactPlacementState::~AArtifactPlacementState()
{
}

void AArtifactPlacementState::OnDeactivate()
{
    RemovePositionDecal();
    AScrollingState::OnDeactivate();
}

void AArtifactPlacementState::DeployArtifact_CarnivoreLure(const Toshi::TVector2& point)
{
    Toshi::TVector3 position(point.x, 0.0f, point.y);
    ADeployArtifactServiceTarget* target = new ADeployArtifactServiceTarget(position, 1);
    AParkManager::GetParkManager()->GetRangerControllerList()->AddServiceTarget(target);
}

bool __stdcall AArtifactPlacementState::IsPositionValid(const Toshi::TVector2& position)
{
    if (AParkManager::GetTerrain()->IsObstructed(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.y)))
    {
        return false;
    }
    return true;
}
