// AArtifactPlacementState: the state of placing an artifact.
#include "AArtifactPlacementState.h"
#include "TNewDelete.h"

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
    m_unk64 = 0;
    m_unk70 = false;
}

AArtifactPlacementState::~AArtifactPlacementState()
{
}
