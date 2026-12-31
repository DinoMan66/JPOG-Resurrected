// AAnimParticleLibrary: the settings of the particles that animations start.
#include "AAnimParticleLibrary.h"

AAnimParticleLibrary::AAnimParticleSetting* AAnimParticleLibrary::GetSetting(const Toshi::TCString& name)
{
    for (Toshi::TNodeList<AAnimParticleSetting>::Iterator it = m_oSettings.Begin(); it != Toshi::TNodeList<AAnimParticleSetting>::Iterator(m_oSettings.End()); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

// The list of settings deletes them as it goes
AAnimParticleLibrary::~AAnimParticleLibrary()
{
}

AAnimParticleLibrary::AAnimParticleLibrary()
{
}
