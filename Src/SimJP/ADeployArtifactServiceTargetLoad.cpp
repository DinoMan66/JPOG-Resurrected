// ADeployArtifactServiceTarget: reading a saved one.
#include "ADeployArtifactServiceTarget.h"
#include "ASaveData.h"

bool ADeployArtifactServiceTarget::Deserialise(ASaveData& data)
{
    AServiceTarget::Deserialise(data);
    data.GetValue("m_vTargetPos", m_oTargetPos);
    return true;
}
