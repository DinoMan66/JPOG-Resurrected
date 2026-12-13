// AAmbientSoundManager: the manager of the park background sounds.
#include "AAmbientSoundManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAmbientSoundManager)

void AAmbientSoundManager::UpdateTornadoSound(float deltaTime)
{
}

void AAmbientSoundManager::UpdateHeatwaveSound(float deltaTime)
{
}

bool AAmbientSoundManager::Destroy()
{
    TurnOffAllSounds();
    return true;
}
