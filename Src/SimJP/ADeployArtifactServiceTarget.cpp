// ADeployArtifactServiceTarget: a job to place an artifact somewhere.
#include "ADeployArtifactServiceTarget.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADeployArtifactServiceTarget)

bool ADeployArtifactServiceTarget::IsUnitTarget() const
{
    return false;
}

bool ADeployArtifactServiceTarget::IsMatch(AServiceTarget& target) const
{
    return false;
}

bool ADeployArtifactServiceTarget::IsMatch(AUnit* unit) const
{
    return false;
}

bool ADeployArtifactServiceTarget::IsValid() const
{
    return true;
}

int ADeployArtifactServiceTarget::GetArtifactType()
{
    return m_iArtifactType;
}

Toshi::TVector3& ADeployArtifactServiceTarget::GetTargetPos()
{
    return m_oTargetPos;
}

ADeployArtifactServiceTarget::~ADeployArtifactServiceTarget()
{
}

const Toshi::TVector3 ADeployArtifactServiceTarget::GetTargetPos() const
{
    return m_oTargetPos;
}

ADeployArtifactServiceTarget::ADeployArtifactServiceTarget(const Toshi::TVector3& position, int artifactType)
    : AServiceTarget(0, static_cast<TargetType>(11), 100, 0)
{
    m_oTargetPos = position;
    m_iArtifactType = artifactType;
}
