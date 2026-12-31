// AParticles: the constructor, which the constructors of the derived classes call out of line. Not exported: the function at 0x6C0160.
#include "AParticles.h"

AParticles::AParticles()
    : m_usNumParticles(0),
      m_usMaxNumParticles(0),
      m_eMaterial(static_cast<AParticleSystem::MATERIAL>(13))
{
}
