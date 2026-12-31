// AParticleSystem: its destruction.
#include "AParticleSystem.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"
#include "TSysShader.h"

AParticleSystem::~AParticleSystem()
{
    sm_pParticleSystem = 0;
    for (int i = 0; i < NUM_MATERIAL_TEXTURES; i++)
    {
        if (m_apMaterials[i])
        {
            m_apMaterials[i]->DestroyResource();
        }
    }
    for (int j = 0; j < NUM_MATERIAL_TEXTURES; j++)
    {
        if (m_apSysMaterials[j])
        {
            m_apSysMaterials[j]->DestroyResource();
        }
    }
}
