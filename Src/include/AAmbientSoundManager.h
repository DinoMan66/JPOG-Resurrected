// AAmbientSoundManager (SimJP.exe): the manager of the park background sounds.
#ifndef AAMBIENTSOUNDMANAGER_H
#define AAMBIENTSOUNDMANAGER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AAmbientSoundManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAmbientSoundManager)

private:
    void UpdateTornadoSound(float deltaTime);
    void UpdateHeatwaveSound(float deltaTime);

private:
    void TurnOffAllSounds();

public:
    bool Destroy();
};

#endif
