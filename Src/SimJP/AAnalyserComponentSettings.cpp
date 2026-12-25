// ATerrainAnalyserComponent and APhotoAnalyser: the settings of the photo analysers.
#include "AComponentClasses.h"
#include "APhotoAnalyser.h"
#include "APhotoAnalyserComponent.h"

void ATerrainAnalyserComponent::LoadAnalyserSettings()
{
}

void APhotoAnalyser::ReloadAllSettings()
{
    for (int i = 0; i < NUM_COMPONENTS; i++)
    {
        m_apComponents[i]->LoadAnalyserSettings();
    }
}