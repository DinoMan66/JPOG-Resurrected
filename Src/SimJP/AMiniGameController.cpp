// AMiniGameController
#include "AMission.h"
#include "TNewDelete.h"

extern unsigned char g_852d40;



Toshi::TEmitter<AMiniGameController, AMiniGameController::MiniGameControllerEvent>& AMiniGameController::GetEventEmitter()
{
    return m_oEventEmitter;
}

void __stdcall AMiniGameController::DeinitialiseStatic()
{
}

void __stdcall AMiniGameController::InitialiseStatic()
{
}

Toshi::TClass& AMiniGameController::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AMiniGameController::CreateObjectInPlace(void* memory)
{
    return new (memory) AMiniGameController;
}

Toshi::TObject* __stdcall AMiniGameController::CreateObject()
{
    return new AMiniGameController;
}

bool __stdcall AMiniGameController::OnMiniGameEvent(AMiniGameController*, AMiniGameState*, AMiniGameState::MiniGameEvent*)
{
    return true;
}

void AMiniGameController::ToggleCheatVehicleShootMode()
{
    if (g_852d40 & 1)
        g_852d40 &= ~1;
    else
        g_852d40 |= 1;
}
