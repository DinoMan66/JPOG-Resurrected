// AMusicManager's options: the music volume.
#include "AMusicManager.h"
#include "AOptions.h"

// The current volume stays if the options do not hold one.
bool AMusicManager::DeserialiseOptions(AOptions& options)
{
    float fVolume = m_fMasterVolume;
    options.GetOption("MusicVolume", fVolume);
    SetMasterVolume(fVolume);
    return true;
}

bool AMusicManager::SerialiseOptions(AOptions& options)
{
    float fVolume = m_fMasterVolume;
    options.PutOption("MusicVolume", fVolume);
    return true;
}

bool __stdcall AMusicManager::OnOptionLoad(AMusicManager* manager, AOptions* options, AOptionLoadEvent* event)
{
    manager->DeserialiseOptions(*options);
    manager->SerialiseOptions(*options);
    return true;
}
