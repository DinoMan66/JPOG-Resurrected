// AParticleSystem (SimJP.exe): the sizes of the particle textures.
#include "AParticleSystem.h"

int AParticleSystem::GetMaterialWidth(MATERIAL material)
{
    return m_apMaterials[material]->GetWidth();
}

int AParticleSystem::GetMaterialHeight(MATERIAL material)
{
    return m_apMaterials[material]->GetHeight();
}
