// ADeployArtifactServiceTarget: saving.
#include "ADeployArtifactServiceTarget.h"
#include "ASaveData.h"

bool ADeployArtifactServiceTarget::Serialise(ASaveData& data)
{
    AServiceTarget::Serialise(data);
    data.PutValue("m_vTargetPos", m_oTargetPos);
    return true;
}
