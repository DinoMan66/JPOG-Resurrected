// AAnimParticleLibrary: the settings of the particles that animations start.
#include "AAnimParticleLibrary.h"

AAnimParticleLibrary::AAnimParticleSetting* AAnimParticleLibrary::GetSetting(const Toshi::TCString& name)
{
    for (Toshi::TNodeList<AAnimParticleSetting>::Iterator it = m_oSettings.Begin(); it != m_oSettings.End(); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}
